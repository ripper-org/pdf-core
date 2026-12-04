#include "font_test_helpers.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/content/page_contents.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/resource/font_resources.hpp"
#include "ripper/pdf/core/document/font/simple/type1_font.hpp"
#include "ripper/pdf/core/document/graphics/brush/brush.hpp"

#include <catch2/catch_test_macros.hpp>

namespace ripper::pdf::core
{
TEST_CASE("font_resources registers a typed font and feeds the brush", "[font][page_fonts][write]")
{
    writer_document fixture;
    auto target = fixture.first_page();

    auto helvetica = type1_font::create_standard(fixture.doc(), standard_font::helvetica);
    auto fonts = target.resources().fonts();

    const auto registered = fonts.add(helvetica);
    REQUIRE(registered.name() == "F1");
    REQUIRE(registered.face().name() == "Helvetica");
    REQUIRE(registered.is_latin_standard());
    REQUIRE(fonts.has(registered.name()));

    const auto* entry = fonts.find(registered.name());
    REQUIRE(entry != nullptr);
    REQUIRE(entry->is_indirect_reference());
    REQUIRE(*entry->as_indirect_reference() == helvetica.obj().identity().reference());

    auto painter = target.brush(graphics::brush_mode::append);
    painter.text().set_font(registered, 12.0).show("Hi").end();

    auto contents = target.content();
    REQUIRE(contents.size() == 1);
    REQUIRE(decoded_text(*contents.at(0).stream()) == "BT\n/F1 12.0 Tf\n(Hi) Tj\nET\n");

    const auto courier = fonts.add_standard(standard_font::courier);
    REQUIRE(courier.name() == "F2");
    REQUIRE(courier.face().name() == "Courier");
    REQUIRE(fonts.has("F2"));
}
} // namespace ripper::pdf::core
