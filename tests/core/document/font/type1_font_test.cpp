#include "font_test_helpers.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/content/page_contents.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/resource/font_resources.hpp"
#include "ripper/pdf/core/document/font/font.hpp"
#include "ripper/pdf/core/document/font/simple/type1_font.hpp"
#include "ripper/pdf/core/document/graphics/brush/brush.hpp"

#include <catch2/catch_test_macros.hpp>
#include <string>

namespace ripper::pdf::core
{
TEST_CASE("create_standard builds a Type 1 font dictionary", "[font]")
{
    writer_document fixture;

    auto helvetica = type1_font::create_standard(fixture.doc(), standard_font::helvetica);

    REQUIRE(helvetica.subtype() == "Type1");
    REQUIRE(helvetica.base_font() == "Helvetica");
    REQUIRE(helvetica.name().has_value());
    REQUIRE(*helvetica.name() == "Helvetica");
    REQUIRE(helvetica.encoding().name() == "StandardEncoding");
    REQUIRE_FALSE(helvetica.is_composite());

    const auto& dictionary = helvetica.dictionary();
    REQUIRE(dictionary.get_name("Type")->value == "Font");

    const auto face = helvetica.face();
    REQUIRE(face.name() == "Helvetica");
    REQUIRE(face.is_latin_standard());

    auto symbol = type1_font::create_standard(fixture.doc(), standard_font::symbol);
    REQUIRE(symbol.base_font() == "Symbol");
    REQUIRE(symbol.encoding().empty());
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

        auto helvetica = type1_font::create_standard(doc, standard_font::helvetica);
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

    const auto* entry = fonts.find("F1");
    REQUIRE(entry != nullptr);

    auto* font_object = read_back.resolve_object(*entry->as_indirect_reference());
    REQUIRE(font_object != nullptr);

    font loaded{*font_object};
    REQUIRE(loaded.base_font() == "Helvetica");
    REQUIRE(loaded.subtype() == "Type1");
    REQUIRE(loaded.face().is_latin_standard());

    auto contents = target->content();
    REQUIRE(contents.size() == 1);
    REQUIRE(decoded_text(*contents.at(0).stream()) == "BT\n/F1 11.0 Tf\n(Hello) Tj\nET\n");
}
} // namespace ripper::pdf::core
