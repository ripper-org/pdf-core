#include "font_test_helpers.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/content/page_contents.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/resource/font_resources.hpp"
#include "ripper/pdf/core/document/font/standard_type1_font.hpp"
#include "ripper/pdf/core/document/graphics/brush/brush.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

namespace ripper::pdf::core
{
TEST_CASE("font_resources registers a generic font and feeds the brush",
          "[font][page_fonts][write]")
{
    writer_document fixture;
    auto target = fixture.first_page();

    auto helvetica = standard_type1_font::helvetica(fixture.doc());
    auto fonts = target.resources().fonts();

    const auto name = fonts.add(helvetica);
    REQUIRE(name == "F1");
    REQUIRE(fonts.has(name));

    auto loaded = fonts.get(name);
    REQUIRE(loaded.has_value());
    REQUIRE(loaded->is_indirect());
    REQUIRE(loaded->base_font() == "Helvetica");
    REQUIRE(loaded->is_latin_standard());
    REQUIRE(loaded->view().owner().identity().reference() ==
            helvetica.view().owner().identity().reference());

    auto painter = target.brush(graphics::brush_mode::append);
    painter.text().set_font(name, 12.0).show("Hi").end();

    auto contents = target.content();
    REQUIRE(contents.size() == 1);
    REQUIRE(decoded_text(*contents.at(0).stream()) == "BT\n/F1 12.0 Tf\n(Hi) Tj\nET\n");

    REQUIRE(fonts.add(standard_type1_font::courier(fixture.doc())) == "F2");
    auto courier = fonts.get("F2");
    REQUIRE(courier.has_value());
    REQUIRE(courier->base_font() == "Courier");
    REQUIRE(fonts.has("F2"));
}

TEST_CASE("font_resources looks fonts up through the generic font API", "[font][page_fonts]")
{
    writer_document fixture;
    auto target = fixture.first_page();

    auto fonts = target.resources().fonts();
    REQUIRE_FALSE(fonts.get("F1").has_value());

    const auto name = fonts.add(standard_type1_font::helvetica(fixture.doc()));

    auto loaded = fonts.get(name);
    REQUIRE(loaded.has_value());
    REQUIRE(loaded->is_indirect());
    REQUIRE(loaded->base_font() == "Helvetica");
    REQUIRE(loaded->measure("Hello World", 12.0) == Catch::Approx(62.004));

    REQUIRE_FALSE(fonts.get("F9").has_value());
}

TEST_CASE("font_resources stores direct font dictionaries", "[font][page_fonts]")
{
    writer_document fixture;
    auto target = fixture.first_page();

    dictionary_object dict;
    dict.set("Type", object{name_object{"Font"}});
    dict.set("Subtype", object{name_object{"Type1"}});
    dict.set("BaseFont", object{name_object{"Helvetica"}});

    object direct_value{std::move(dict)};
    font direct_view{direct_value, target.obj()};

    auto fonts = target.resources().fonts();
    fonts.set("Direct", direct_view);

    auto loaded = fonts.get("Direct");
    REQUIRE(loaded.has_value());
    REQUIRE_FALSE(loaded->is_indirect());
    REQUIRE(loaded->base_font() == "Helvetica");
    REQUIRE(loaded->measure("Hello", 10.0) == Catch::Approx(22.78));
}
} // namespace ripper::pdf::core
