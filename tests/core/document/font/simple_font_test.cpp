#include "font_test_helpers.hpp"
#include "ripper/pdf/core/document/font/simple/type1_font.hpp"
#include "ripper/pdf/core/document/object/object.hpp"
#include "ripper/pdf/core/document/object_manager.hpp"

#include <catch2/catch_test_macros.hpp>
#include <cstdint>
#include <utility>

namespace ripper::pdf::core
{
TEST_CASE("simple_font exposes typed metric helpers", "[font][simple_font]")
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
    dict.set("Encoding", object{name_object{"WinAnsiEncoding"}});

    auto& obj = object_manager::allocate_object(fixture.doc(), object{std::move(dict)});
    type1_font parsed{obj};

    REQUIRE(parsed.first_char() == 65);
    REQUIRE(parsed.last_char() == 66);
    REQUIRE(parsed.widths().has_value());
    REQUIRE(parsed.widths()->size() == 2);
    REQUIRE(parsed.width(65) == 500.0);
    REQUIRE(parsed.width(66) == 600.0);
    REQUIRE_FALSE(parsed.width(67).has_value());
    REQUIRE_FALSE(parsed.width(64).has_value());

    REQUIRE(parsed.encoding().is_name());
    REQUIRE(parsed.encoding().name() == "WinAnsiEncoding");
    REQUIRE(parsed.encoding().base_encoding().empty());
}
} // namespace ripper::pdf::core
