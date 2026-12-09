#pragma once

#include "ripper/pdf/core/document/object/helpers/object_view.hpp"

namespace ripper::pdf::core
{
class dictionary_object;

/// Typed view over a `/FontDescriptor` dictionary (ISO 32000-1 §9.8).
///
/// The descriptor may be direct or indirect; `object_view` hides the
/// difference. A descriptor describes a simple font or a CIDFont, not a
/// composite Type 0 font (whose descendant carries the descriptor).
///
/// The owning document must outlive the view.
class font_descriptor
{
public:
    /// Wraps an object as a font descriptor.
    ///
    /// @throws logic_exception if the object is not a dictionary.
    explicit font_descriptor(object_view view);

    /// Returns the underlying object view.
    [[nodiscard]] object_view& view() noexcept;
    [[nodiscard]] const object_view& view() const noexcept;

    /// Returns the descriptor dictionary.
    [[nodiscard]] dictionary_object& dictionary();
    [[nodiscard]] const dictionary_object& dictionary() const;

    /// Returns the descriptor's `/MissingWidth`, or 0 when absent.
    [[nodiscard]] double missing_width() const;

    /// Returns `true` when the descriptor carries an embedded font program
    /// (`/FontFile`, `/FontFile2` or `/FontFile3`).
    [[nodiscard]] bool is_embedded() const;

private:
    object_view view_;
};
} // namespace ripper::pdf::core
