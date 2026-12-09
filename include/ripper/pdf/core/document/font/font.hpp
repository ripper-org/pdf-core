#pragma once

#include "ripper/pdf/core/document/font/font_descriptor.hpp"
#include "ripper/pdf/core/document/font/font_face.hpp"
#include "ripper/pdf/core/document/font/standard_font.hpp"
#include "ripper/pdf/core/document/object/helpers/object_view.hpp"

#include <cstdint>
#include <optional>
#include <string_view>

namespace ripper::pdf::core
{
class dictionary_object;

/// Generic view over a PDF font dictionary (ISO 32000-1 §9.6).
///
/// A font may be held as its own indirect object or as a direct dictionary
/// inside a resource dictionary; `object_view` hides the difference. Subtype
/// handling is internal, so callers interact with one API regardless of the
/// concrete font type.
///
/// The owning document must outlive the view.
class font
{
public:
    /// Wraps `view` as a font.
    ///
    /// @throws logic_exception if the viewed object is not a dictionary.
    explicit font(object_view view);

    /// Wraps an indirect object as a font.
    ///
    /// @throws logic_exception if the object is not a dictionary.
    explicit font(indirect_object& obj);

    /// Wraps a direct font dictionary.
    ///
    /// @throws logic_exception if `value` is not a dictionary.
    font(object& value, indirect_object& owner);

    /// Returns the underlying object view.
    [[nodiscard]] object_view& view() noexcept;
    [[nodiscard]] const object_view& view() const noexcept;

    /// Returns `true` when the font is held in an indirect object.
    [[nodiscard]] bool is_indirect() const noexcept;

    /// Returns the document that owns the font.
    [[nodiscard]] document& document() const;

    /// Returns the font dictionary.
    [[nodiscard]] dictionary_object& dictionary();
    [[nodiscard]] const dictionary_object& dictionary() const;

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

    /// Returns a view over `/FontDescriptor`, or `std::nullopt` when it is
    /// absent.
    ///
    /// For a composite Type 0 font the descriptor of the first descendant
    /// CIDFont is returned.
    [[nodiscard]] std::optional<font_descriptor> descriptor();

    /// Returns `true` when the font program is embedded in the document.
    ///
    /// Standard-14 fonts are never embedded; Type 3 fonts embed their glyph
    /// procedures directly and report `true` when `/CharProcs` is present.
    [[nodiscard]] bool is_embedded() const;

    /// Returns the horizontal advance for `code` in text space at a font size
    /// of 1.
    ///
    /// For Type 1, TrueType and Type 3 fonts the code is a single byte. Widths
    /// are taken from `/Widths`; standard-14 fonts without `/Widths` fall back
    /// to their Adobe Core 14 metrics. Composite-font decoding is not
    /// implemented yet and throws.
    ///
    /// @throws logic_exception for an unsupported composite font.
    [[nodiscard]] double glyph_width(std::uint32_t code) const;

    /// Returns the advance width of `text` at `font_size`, in text space units.
    ///
    /// `text` must already be encoded for this font. Character-code decoding is
    /// kept separate from glyph-width lookup so composite fonts can add
    /// multi-byte CMaps without changing the measurement API.
    ///
    /// @throws logic_exception for an unsupported composite font.
    [[nodiscard]] double measure(std::string_view text, double font_size) const;

    /// Returns `true` when `/Subtype` is `/Type0` (a composite font).
    [[nodiscard]] bool is_composite() const;

    /// Returns `true` when `/BaseFont` names one of the standard-14 fonts.
    ///
    /// A subset prefix (`ABCDEF+`) is ignored.
    [[nodiscard]] bool is_standard() const;

    /// Returns the standard-14 font matching `/BaseFont`, if any.
    [[nodiscard]] std::optional<standard_font> standard() const;

private:
    enum class font_kind
    {
        type1,
        mm_type1,
        true_type,
        type0,
        type3,
        unknown
    };

    [[nodiscard]] font_kind kind() const;

    /// Returns the `/Encoding` name, or `/BaseEncoding` for an encoding
    /// dictionary. Empty means the font's built-in encoding.
    [[nodiscard]] std::string_view encoding_name() const;

    /// Returns the raw simple-font width in glyph space, or 0 when unknown.
    [[nodiscard]] double raw_simple_width(std::uint8_t code) const;

    /// Returns the factor that maps glyph-space widths to text space at a font
    /// size of 1.
    [[nodiscard]] double glyph_scale() const;

    /// Returns `/MissingWidth` from the font descriptor, or 0.
    [[nodiscard]] double missing_width() const;

    /// Returns the `/FontDescriptor` slot, following the Type 0 descendant chain.
    [[nodiscard]] object* descriptor_entry();

    /// Resolves `value` to a dictionary, following one indirect reference.
    [[nodiscard]] const dictionary_object* resolve_dictionary(const object* value) const;

    /// Returns the descriptor dictionary, following the Type 0 descendant chain.
    [[nodiscard]] const dictionary_object* descriptor_dictionary() const;

    object_view view_;
};
} // namespace ripper::pdf::core
