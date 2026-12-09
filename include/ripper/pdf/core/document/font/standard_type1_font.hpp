#pragma once

#include "ripper/pdf/core/document/font/font.hpp"
#include "ripper/pdf/core/document/font/standard_font.hpp"

#include <string_view>

namespace ripper::pdf::core
{
class document;

/// Factory for the standard-14 Type 1 fonts (ISO 32000-1 §9.6.2.2).
///
/// Each method allocates an indirect font dictionary in the active revision and
/// returns the generic `font` interface. Construction is intentionally separate
/// from the `font` view so that adding Type 1, TrueType, Type 0 or Type 3
/// factories does not change the resource dictionary API.
class standard_type1_font
{
public:
    /// Creates `value` with its built-in encoding name (`StandardEncoding` for
    /// the twelve Latin text fonts, none for the symbolic ones).
    ///
    /// @throws logic_exception if the font object cannot be committed.
    [[nodiscard]] static font create(document& doc, standard_font value);

    /// Creates `value` with an explicit encoding name.
    ///
    /// Pass `""` to omit `/Encoding` and rely on the font's built-in encoding.
    ///
    /// @throws logic_exception if the font object cannot be committed.
    [[nodiscard]] static font create(document& doc, standard_font value, std::string_view encoding);

    [[nodiscard]] static font helvetica(document& doc);
    [[nodiscard]] static font helvetica_bold(document& doc);
    [[nodiscard]] static font helvetica_oblique(document& doc);
    [[nodiscard]] static font helvetica_bold_oblique(document& doc);
    [[nodiscard]] static font times_roman(document& doc);
    [[nodiscard]] static font times_bold(document& doc);
    [[nodiscard]] static font times_italic(document& doc);
    [[nodiscard]] static font times_bold_italic(document& doc);
    [[nodiscard]] static font courier(document& doc);
    [[nodiscard]] static font courier_bold(document& doc);
    [[nodiscard]] static font courier_oblique(document& doc);
    [[nodiscard]] static font courier_bold_oblique(document& doc);
    [[nodiscard]] static font symbol(document& doc);
    [[nodiscard]] static font zapf_dingbats(document& doc);
};
} // namespace ripper::pdf::core
