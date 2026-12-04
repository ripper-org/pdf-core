#pragma once

#include "ripper/pdf/core/document/font/font.hpp"
#include "ripper/pdf/core/document/font/simple/font_encoding.hpp"

#include <cstdint>
#include <initializer_list>
#include <optional>
#include <span>
#include <string_view>

namespace ripper::pdf::core
{
class object;

/// Typed view over a simple font dictionary (§9.6).
///
/// Simple fonts map single-byte character codes to glyphs. This base holds the
/// entries shared by Type 1, TrueType and Type 3 fonts. Use the concrete
/// subtype views for creation and subtype-specific entries.
///
/// The owning `indirect_object` must outlive the view.
class simple_font : public font
{
public:
    /// Wraps a font whose `/Subtype` is one of `Type1`, `MMType1`,
    /// `TrueType` or `Type3`.
    ///
    /// @throws logic_exception if the object is not a simple font.
    explicit simple_font(indirect_object& obj);

    /// Returns `/FirstChar`, or `std::nullopt` when absent or not a number.
    [[nodiscard]] std::optional<std::int64_t> first_char() const;

    /// Returns `/LastChar`, or `std::nullopt` when absent or not a number.
    [[nodiscard]] std::optional<std::int64_t> last_char() const;

    /// Returns `/Widths` as a view over the array elements, or `std::nullopt`
    /// when the entry is absent or not an array.
    [[nodiscard]] std::optional<std::span<const object>> widths() const;

    /// Returns the glyph width for `code` in glyph space, or `std::nullopt`
    /// when the code is outside `/FirstChar` … `/LastChar` or the entry is
    /// missing.
    [[nodiscard]] std::optional<double> width(std::uint8_t code) const;

    /// Returns a view over `/Encoding`.
    ///
    /// The view is empty when the entry is absent, which means the font's
    /// built-in encoding applies.
    [[nodiscard]] font_encoding encoding() const;

protected:
    /// Wraps a font, accepting only the given `/Subtype` names.
    ///
    /// @throws logic_exception if `/Subtype` is not one of `allowed`.
    simple_font(indirect_object& obj, std::initializer_list<std::string_view> allowed);
};
} // namespace ripper::pdf::core
