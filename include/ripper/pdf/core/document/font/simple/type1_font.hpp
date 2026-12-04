#pragma once

#include "ripper/pdf/core/document/font/simple/simple_font.hpp"
#include "ripper/pdf/core/document/font/standard_font.hpp"

#include <string_view>

namespace ripper::pdf::core
{
class document;
class indirect_object;

/// Typed view over a Type 1 font dictionary (§9.6.2).
///
/// This includes the standard-14 fonts, which are Type 1 fonts supplied by the
/// reader. `create_standard()` allocates the dictionary for one of them.
///
/// The owning `indirect_object` must outlive the view.
class type1_font : public simple_font
{
public:
    /// Wraps a font whose `/Subtype` is `/Type1` or `/MMType1`.
    ///
    /// @throws logic_exception if the object is not a Type 1 font.
    explicit type1_font(indirect_object& obj);

    /// Allocates a standard-14 Type 1 font and commits it to the active
    /// revision, using the standard font's built-in encoding name
    /// (`StandardEncoding` for Latin fonts, none for the symbolic ones).
    ///
    /// The dictionary contains `/Type /Font`, `/Subtype /Type1`, `/BaseFont`,
    /// `/Name`, and `/Encoding` when an encoding applies.
    ///
    /// Standard-14 fonts are not embedded, and metrics entries are omitted as
    /// permitted by §9.6.2.2.
    ///
    /// @throws logic_exception if the commit fails.
    [[nodiscard]] static type1_font create_standard(document& doc, standard_font value);

    /// Same as above with an explicit encoding name.
    ///
    /// Pass `""` to omit `/Encoding` and rely on the font's built-in encoding.
    ///
    /// @throws logic_exception if the commit fails.
    [[nodiscard]] static type1_font create_standard(document& doc, standard_font value,
                                                    std::string_view encoding);
};
} // namespace ripper::pdf::core
