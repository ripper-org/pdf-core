#pragma once

#include "ripper/pdf/core/document/font/standard_font.hpp"

#include <string>
#include <string_view>

namespace ripper::pdf::core
{
class dictionary_object;

/// Immutable, document-independent description of a font face.
///
/// A `font` is a live view over a font dictionary; a `font_face` is a cheap
/// value projection of the entries that identify it: `/BaseFont`, `/Subtype`,
/// and `/Encoding`. It owns its strings, so it can outlive the dictionary and
/// be passed around freely.
///
/// The name deliberately avoids `font_descriptor`, which is already a PDF
/// object (`/FontDescriptor`, ISO 32000-1 §9.8).
class font_face
{
public:
    /// Creates an empty face: no name, no subtype, not standard.
    font_face() = default;

    /// Projects a font dictionary into a face.
    ///
    /// `/Encoding` is copied only when it is a name. A custom encoding
    /// dictionary is reported as an empty encoding.
    [[nodiscard]] static font_face from(const dictionary_object& dictionary);

    /// Creates the face of a standard-14 font, as `create_standard()` writes it.
    [[nodiscard]] static font_face from(standard_font value);

    /// Returns `/BaseFont`, or an empty view when absent.
    ///
    /// The view points into this face; bind the face to a variable before
    /// keeping the view. Calling this on a temporary is rejected at compile
    /// time.
    [[nodiscard]] std::string_view name() const& noexcept;
    [[nodiscard]] std::string_view name() && = delete;

    /// Returns `/Subtype`, or an empty view when absent.
    [[nodiscard]] std::string_view subtype() const& noexcept;
    [[nodiscard]] std::string_view subtype() && = delete;

    /// Returns the declared `/Encoding` name, or the encoding a standard font
    /// is created with. Empty when neither applies.
    [[nodiscard]] std::string_view encoding() const& noexcept;
    [[nodiscard]] std::string_view encoding() && = delete;

    /// Returns `true` when `/BaseFont` names one of the standard-14 fonts.
    ///
    /// A subset prefix (`ABCDEF+`) is ignored.
    [[nodiscard]] bool is_standard() const noexcept;

    /// Returns `true` for the twelve standard text fonts; `Symbol` and
    /// `ZapfDingbats` return `false`.
    [[nodiscard]] bool is_latin_standard() const noexcept;

    /// Returns `true` when this face is a standard font but not a Latin text
    /// font.
    [[nodiscard]] bool is_symbolic() const noexcept;

    /// Returns `true` when `/Subtype` is `/Type0` (a composite font).
    [[nodiscard]] bool is_composite() const noexcept;

    bool operator==(const font_face&) const = default;

private:
    font_face(std::string name, std::string subtype, std::string encoding, bool standard,
              bool latin_standard);

    std::string name_;
    std::string subtype_;
    std::string encoding_;
    bool standard_ = false;
    bool latin_standard_ = false;
};
} // namespace ripper::pdf::core
