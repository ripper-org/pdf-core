#pragma once

#include <string_view>

namespace ripper::pdf::core
{
class array_object;
class object;

/// Non-owning view over a simple font's `/Encoding` entry (§9.6.6).
///
/// `/Encoding` is either a name (`/WinAnsiEncoding`, `/MacRomanEncoding`,
/// `/StandardEncoding`) or a dictionary with `/BaseEncoding` and
/// `/Differences`.
///
/// The entry and its owning font dictionary must outlive the view.
class font_encoding
{
public:
    /// Creates an empty view (no `/Encoding` entry).
    font_encoding() noexcept = default;

    /// Wraps the `/Encoding` object, which may be `nullptr`.
    explicit font_encoding(const object* value) noexcept : value_{value} {}

    /// Returns `true` when the entry is absent or null.
    [[nodiscard]] bool empty() const noexcept;

    /// Returns `true` when `/Encoding` is a name.
    [[nodiscard]] bool is_name() const noexcept;

    /// Returns `true` when `/Encoding` is a dictionary.
    [[nodiscard]] bool is_dictionary() const noexcept;

    /// Returns the name encoding, or an empty view when this is a dictionary
    /// or the entry is absent.
    [[nodiscard]] std::string_view name() const noexcept;

    /// Returns `/BaseEncoding` from an encoding dictionary, or an empty view.
    [[nodiscard]] std::string_view base_encoding() const noexcept;

    /// Returns `/Differences` from an encoding dictionary, or `nullptr`.
    [[nodiscard]] const array_object* differences() const noexcept;

    /// Returns the underlying entry, which may be `nullptr`.
    [[nodiscard]] const object* value() const noexcept;

private:
    const object* value_ = nullptr;
};
} // namespace ripper::pdf::core
