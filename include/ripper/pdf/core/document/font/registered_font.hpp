#pragma once

#include "ripper/pdf/core/document/font/font.hpp"
#include "ripper/pdf/core/document/font/font_face.hpp"

#include <string>
#include <string_view>

namespace ripper::pdf::core
{
/// A font registered under a resource name, as returned by
/// `font_resources::add()` / `font_resources::get()`.
///
/// This is a library handle, not a PDF object: no document entry corresponds to
/// "F1 → this font". It bundles the resource name (used by `Tf`) with the live
/// font view.
///
/// The underlying document must outlive the handle.
class registered_font
{
public:
    /// @param name the resource name, e.g. `"F1"`.
    /// @param value the registered font.
    registered_font(std::string name, font value);

    /// Returns the resource name, without the leading `/` (`"F1"`).
    [[nodiscard]] std::string_view name() const noexcept;

    /// Returns the live view over the registered font dictionary.
    [[nodiscard]] const font& value() const noexcept;

    /// Returns the current face of the registered font.
    [[nodiscard]] font_face face() const;

    /// Returns `true` for the twelve standard Latin text fonts.
    [[nodiscard]] bool is_latin_standard() const;

private:
    std::string name_;
    font value_;
};
} // namespace ripper::pdf::core
