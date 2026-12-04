#pragma once

#include "ripper/pdf/core/document/font/font_face.hpp"
#include "ripper/pdf/core/document/font/standard_font.hpp"
#include "ripper/pdf/core/document/object/helpers/indirect_object_view.hpp"

#include <optional>
#include <string_view>

namespace ripper::pdf::core
{
class dictionary_object;
class indirect_object;

/// Typed view over a font dictionary (ISO 32000-1 §9.6).
///
/// This is the base view for the font hierarchy. It validates only the shape
/// needed to hand the font to a content stream and exposes the entries common
/// to every font. Constructor-specific views currently model Type 1 fonts and
/// the standard 14.
///
/// The owning `indirect_object` must outlive the view.
class font : public indirect_object_view
{
public:
    /// Wraps `obj` as a font.
    ///
    /// @throws logic_exception if `obj` does not hold a dictionary.
    explicit font(indirect_object& obj);

    /// Returns the font dictionary.
    [[nodiscard]] const dictionary_object& dictionary() const;
    [[nodiscard]] dictionary_object& dictionary();

    /// Returns an immutable projection of the identifying dictionary entries.
    ///
    /// The returned face owns its strings, but its string accessors are only
    /// valid while the face is alive, so bind it to a variable before taking a
    /// view from it.
    [[nodiscard]] font_face face() const;

    /// Returns `/Subtype` (for example `"Type1"`, `"TrueType"`, `"Type0"`), or
    /// an empty view when the entry is absent.
    [[nodiscard]] std::string_view subtype() const;

    /// Returns `/BaseFont`, or an empty view when the entry is absent.
    [[nodiscard]] std::string_view base_font() const;

    /// Returns `/Name` (required for non-standard Type 1 fonts), or
    /// `std::nullopt` when the entry is absent or is not a name.
    [[nodiscard]] std::optional<std::string_view> name() const;

    /// Returns `true` when `/Subtype` is `/Type0` (a composite font).
    [[nodiscard]] bool is_composite() const;

    /// Returns `true` when `/BaseFont` names one of the standard-14 fonts.
    ///
    /// A subset prefix (`ABCDEF+`) is ignored.
    [[nodiscard]] bool is_standard() const;

    /// Returns the standard-14 font matching `/BaseFont`, if any.
    [[nodiscard]] std::optional<standard_font> standard() const;
};
} // namespace ripper::pdf::core
