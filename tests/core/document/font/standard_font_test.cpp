#include "ripper/pdf/core/document/font/standard_font.hpp"

#include <catch2/catch_test_macros.hpp>
#include <optional>

namespace ripper::pdf::core
{
namespace
{
static_assert(standard_font{standard_font::kind::helvetica}.name() == "Helvetica");
static_assert(standard_font::helvetica.name() == "Helvetica");
static_assert(standard_font::helvetica_bold_oblique.name() == "Helvetica-BoldOblique");
static_assert(standard_font::zapf_dingbats.name() == "ZapfDingbats");
static_assert(standard_font{standard_font::kind::symbol}.is_symbolic());
static_assert(standard_font::symbol.is_symbolic());
static_assert(standard_font::helvetica.is_latin_standard());
static_assert(standard_font{standard_font::kind::helvetica}.default_encoding() ==
              "StandardEncoding");
static_assert(standard_font::helvetica.default_encoding() == "StandardEncoding");
static_assert(standard_font::from_name("Helvetica") == standard_font::helvetica);
static_assert(standard_font::from_name("ABCDEF+Times-Bold") == standard_font::times_bold);
static_assert(standard_font::from_name("Arial") == std::nullopt);
} // namespace

TEST_CASE("standard_font exposes names and flags", "[font][standard_font]")
{
    REQUIRE(standard_font::helvetica.name() == "Helvetica");
    REQUIRE(standard_font::helvetica_bold_oblique.name() == "Helvetica-BoldOblique");
    REQUIRE(standard_font::times_roman.name() == "Times-Roman");
    REQUIRE(standard_font::courier_bold.name() == "Courier-Bold");
    REQUIRE(standard_font::symbol.name() == "Symbol");
    REQUIRE(standard_font::zapf_dingbats.name() == "ZapfDingbats");

    REQUIRE(standard_font::helvetica.is_latin_standard());
    REQUIRE_FALSE(standard_font::helvetica.is_symbolic());
    REQUIRE(standard_font::symbol.is_symbolic());
    REQUIRE_FALSE(standard_font::symbol.is_latin_standard());

    REQUIRE(standard_font::helvetica.default_encoding() == "StandardEncoding");
    REQUIRE(standard_font::zapf_dingbats.default_encoding().empty());

    REQUIRE(standard_font::helvetica == standard_font{standard_font::kind::helvetica});
    REQUIRE(standard_font::helvetica.get_kind() == standard_font::kind::helvetica);
}

TEST_CASE("standard_font::from_name recognizes names and subset prefixes", "[font][standard_font]")
{
    const auto helvetica = standard_font::from_name("Helvetica");
    REQUIRE(helvetica.has_value());
    REQUIRE(*helvetica == standard_font::helvetica);

    const auto subset = standard_font::from_name("ABCDEF+Times-Bold");
    REQUIRE(subset.has_value());
    REQUIRE(*subset == standard_font::times_bold);

    REQUIRE_FALSE(standard_font::from_name("Arial").has_value());
    REQUIRE_FALSE(standard_font::from_name("ABCDE+Helvetica").has_value());
    REQUIRE_FALSE(standard_font::from_name("abcdef+Helvetica").has_value());
}
} // namespace ripper::pdf::core
