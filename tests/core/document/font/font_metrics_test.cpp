#include "font_test_helpers.hpp"
#include "ripper/pdf/core/document/font/font.hpp"
#include "ripper/pdf/core/document/font/standard_type1_font.hpp"
#include "ripper/pdf/core/document/object/object.hpp"
#include "ripper/pdf/core/document/object_manager.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cstdint>
#include <utility>

namespace ripper::pdf::core
{
TEST_CASE("standard fonts measure with Core 14 metrics", "[font][metrics]")
{
    writer_document fixture;

    auto helvetica = standard_type1_font::helvetica(fixture.doc());
    REQUIRE(helvetica.glyph_width('H') == Catch::Approx(0.722));
    REQUIRE(helvetica.glyph_width(' ') == Catch::Approx(0.278));
    REQUIRE(helvetica.measure("Hello World", 12.0) == Catch::Approx(62.004));

    auto courier = standard_type1_font::courier(fixture.doc());
    REQUIRE(courier.glyph_width('x') == Catch::Approx(0.6));
    REQUIRE(courier.measure("abc", 10.0) == Catch::Approx(18.0));
}

TEST_CASE("standard fonts honour a declared encoding", "[font][metrics]")
{
    writer_document fixture;

    auto win_ansi =
        standard_type1_font::create(fixture.doc(), standard_font::helvetica, "WinAnsiEncoding");
    const auto win_ansi_face = win_ansi.face();
    REQUIRE(win_ansi_face.encoding() == "WinAnsiEncoding");
    REQUIRE(win_ansi.glyph_width(0x93) == Catch::Approx(0.333));
    REQUIRE(win_ansi.measure(std::string_view{"\x93", 1}, 10.0) == Catch::Approx(3.33));
}

TEST_CASE("font widths come from /Widths when present", "[font][metrics]")
{
    writer_document fixture;

    dictionary_object dict;
    dict.set("Type", object{name_object{"Font"}});
    dict.set("Subtype", object{name_object{"Type1"}});
    dict.set("BaseFont", object{name_object{"Helvetica"}});
    dict.set("FirstChar", object{std::int64_t{65}});
    dict.set("LastChar", object{std::int64_t{66}});
    dict.set("Widths", object{array_object{array_object::storage_type{object{std::int64_t{500}},
                                                                      object{std::int64_t{600}}}}});

    auto& obj = object_manager::allocate_object(fixture.doc(), object{std::move(dict)});
    font parsed{obj};

    REQUIRE(parsed.glyph_width(65) == Catch::Approx(0.5));
    REQUIRE(parsed.glyph_width(66) == Catch::Approx(0.6));
    REQUIRE(parsed.glyph_width(67) == Catch::Approx(0.0));
    REQUIRE(parsed.measure("AB", 10.0) == Catch::Approx(11.0));
}

TEST_CASE("Type 3 widths are scaled by /FontMatrix", "[font][metrics]")
{
    writer_document fixture;

    dictionary_object dict;
    dict.set("Type", object{name_object{"Font"}});
    dict.set("Subtype", object{name_object{"Type3"}});
    dict.set("FirstChar", object{std::int64_t{65}});
    dict.set("LastChar", object{std::int64_t{65}});
    dict.set("Widths", object{array_object{array_object::storage_type{object{std::int64_t{500}}}}});
    dict.set(
        "FontMatrix",
        object{array_object{array_object::storage_type{object{0.002}, object{0.0}, object{0.0},
                                                       object{0.002}, object{0.0}, object{0.0}}}});

    auto& obj = object_manager::allocate_object(fixture.doc(), object{std::move(dict)});
    font parsed{obj};

    REQUIRE(parsed.glyph_width(65) == Catch::Approx(1.0));
    REQUIRE(parsed.measure("A", 10.0) == Catch::Approx(10.0));
}

TEST_CASE("font descriptors expose embedding and missing widths", "[font][descriptor]")
{
    writer_document fixture;

    dictionary_object descriptor;
    descriptor.set("Type", object{name_object{"FontDescriptor"}});
    descriptor.set("MissingWidth", object{std::int64_t{500}});
    descriptor.set("FontFile2", object{std::int64_t{1}});

    dictionary_object dict;
    dict.set("Type", object{name_object{"Font"}});
    dict.set("Subtype", object{name_object{"TrueType"}});
    dict.set("BaseFont", object{name_object{"Custom"}});
    dict.set("FirstChar", object{std::int64_t{65}});
    dict.set("LastChar", object{std::int64_t{65}});
    dict.set("Widths", object{array_object{array_object::storage_type{object{std::int64_t{500}}}}});
    dict.set("FontDescriptor", object{std::move(descriptor)});

    auto& obj = object_manager::allocate_object(fixture.doc(), object{std::move(dict)});
    font parsed{obj};

    REQUIRE(parsed.is_embedded());
    REQUIRE(parsed.glyph_width(66) == Catch::Approx(0.5));

    auto descriptor_view = parsed.descriptor();
    REQUIRE(descriptor_view.has_value());
    REQUIRE_FALSE(descriptor_view->view().is_indirect());
    REQUIRE(descriptor_view->missing_width() == Catch::Approx(500.0));
    REQUIRE(descriptor_view->is_embedded());
}
} // namespace ripper::pdf::core
