#include "font_test_helpers.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/content/page_contents.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/resource/font_resources.hpp"
#include "ripper/pdf/core/document/font/font.hpp"
#include "ripper/pdf/core/document/font/standard_type1_font.hpp"
#include "ripper/pdf/core/document/graphics/brush/brush.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <string>

namespace ripper::pdf::core
{
TEST_CASE("standard_type1_font builds a generic Type 1 font", "[font]")
{
    writer_document fixture;

    auto helvetica = standard_type1_font::helvetica(fixture.doc());

    REQUIRE(helvetica.subtype() == "Type1");
    REQUIRE(helvetica.base_font() == "Helvetica");
    REQUIRE(helvetica.name().has_value());
    REQUIRE(*helvetica.name() == "Helvetica");
    REQUIRE(helvetica.is_indirect());
    REQUIRE(helvetica.is_standard());
    REQUIRE_FALSE(helvetica.is_composite());
    REQUIRE_FALSE(helvetica.is_embedded());
    REQUIRE_FALSE(helvetica.descriptor().has_value());

    const auto face = helvetica.face();
    REQUIRE(face.name() == "Helvetica");
    REQUIRE(face.encoding() == "StandardEncoding");
    REQUIRE(face.is_latin_standard());

    const auto& dictionary = helvetica.dictionary();
    REQUIRE(dictionary.get_name("Type")->value == "Font");

    auto symbol = standard_type1_font::symbol(fixture.doc());
    REQUIRE(symbol.base_font() == "Symbol");
    const auto symbol_face = symbol.face();
    REQUIRE(symbol_face.encoding().empty());
    REQUIRE(symbol.is_standard());
}

TEST_CASE("a standard font survives save and reopen", "[font][e2e][save]")
{
    test_fixture::scoped_temp_file output{"pdf_ripper_core_standard_font_e2e_test.pdf"};

    {
        auto doc = document::create(output.path());

        auto pages = doc.catalog().pages();
        (void)pages.append_page();

        auto target = pages.page(0);
        REQUIRE(target.has_value());

        auto helvetica = standard_type1_font::helvetica(doc);
        const auto registered = target->resources().fonts().add(helvetica);

        target->brush(graphics::brush_mode::append)
            .text()
            .set_font(registered, 11.0)
            .show("Hello")
            .end();

        REQUIRE_NOTHROW(doc.save());
    }

    auto read_back = document::open(output.path());

    auto target = read_back.catalog().pages().page(0);
    REQUIRE(target.has_value());

    auto fonts = target->resources().fonts();
    REQUIRE(fonts.has("F1"));

    auto loaded = fonts.get("F1");
    REQUIRE(loaded.has_value());
    REQUIRE(loaded->value().is_indirect());
    REQUIRE(loaded->value().base_font() == "Helvetica");
    REQUIRE(loaded->value().subtype() == "Type1");
    REQUIRE(loaded->value().face().is_latin_standard());
    REQUIRE(loaded->value().measure("Hello", 11.0) == Catch::Approx(25.058));

    auto contents = target->content();
    REQUIRE(contents.size() == 1);
    REQUIRE(decoded_text(*contents.at(0).stream()) == "BT\n/F1 11.0 Tf\n(Hello) Tj\nET\n");
}
} // namespace ripper::pdf::core
