#include "ripper/pdf/core/document/font/font_face.hpp"
#include "ripper/pdf/core/document/object/object.hpp"

#include <catch2/catch_test_macros.hpp>

namespace ripper::pdf::core
{
TEST_CASE("font_face projects standard and parsed fonts", "[font][font_face]")
{
    const auto standard = font_face::from(standard_font::helvetica);
    REQUIRE(standard.name() == "Helvetica");
    REQUIRE(standard.subtype() == "Type1");
    REQUIRE(standard.encoding() == "StandardEncoding");
    REQUIRE(standard.is_standard());
    REQUIRE(standard.is_latin_standard());
    REQUIRE_FALSE(standard.is_composite());

    const auto symbolic = font_face::from(standard_font::symbol);
    REQUIRE(symbolic.is_standard());
    REQUIRE(symbolic.is_symbolic());
    REQUIRE(symbolic.encoding().empty());

    dictionary_object parsed_dictionary;
    parsed_dictionary.set("Type", object{name_object{"Font"}});
    parsed_dictionary.set("Subtype", object{name_object{"Type0"}});
    parsed_dictionary.set("BaseFont", object{name_object{"ABCDEF+Helvetica"}});

    const auto parsed = font_face::from(parsed_dictionary);
    REQUIRE(parsed.name() == "ABCDEF+Helvetica");
    REQUIRE(parsed.subtype() == "Type0");
    REQUIRE(parsed.is_standard());
    REQUIRE(parsed.is_latin_standard());
    REQUIRE(parsed.is_composite());
}
} // namespace ripper::pdf::core
