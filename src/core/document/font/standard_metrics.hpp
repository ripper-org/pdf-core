#pragma once

#include "ripper/pdf/core/document/font/standard_font.hpp"

#include <cstdint>
#include <string_view>

namespace ripper::pdf::core
{
/// Returns the advance width of `code` in 1/1000 em for a standard-14 font.
///
/// `encoding` is the `/Encoding` name, or an empty view for the font's built-in
/// encoding. Latin text fonts support `StandardEncoding`, `WinAnsiEncoding` and
/// `MacRomanEncoding`; `Symbol` and `ZapfDingbats` always use their built-in
/// encodings.
///
/// Widths are transcribed from Adobe's Core 14 AFM files.
[[nodiscard]] std::uint16_t standard_glyph_width(standard_font font, std::string_view encoding,
                                                 std::uint8_t code) noexcept;
} // namespace ripper::pdf::core
