#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace ripper::pdf::core
{
/// One of the 14 standard Type 1 fonts every conforming reader supplies, so
/// they never need to be embedded (ISO 32000-1 §9.6.2.2, Table 112).
///
/// `enum class` cannot carry behaviour, so this is a PHP-style smart enum: a
/// closed set of constants with methods. Use `get_kind()` when an exhaustive
/// `switch` is needed.
///
/// ```cpp
/// standard_font::helvetica.name();            // "Helvetica"
/// standard_font::symbol.is_latin_standard();  // false
/// ```
class standard_font
{
public:
    /// Underlying closed set, for exhaustive switches.
    enum class kind : std::uint8_t
    {
        helvetica,
        helvetica_bold,
        helvetica_oblique,
        helvetica_bold_oblique,
        times_roman,
        times_bold,
        times_italic,
        times_bold_italic,
        courier,
        courier_bold,
        courier_oblique,
        courier_bold_oblique,
        symbol,
        zapf_dingbats
    };

    constexpr explicit standard_font(kind value) noexcept : kind_{value} {}

    static const standard_font helvetica;
    static const standard_font helvetica_bold;
    static const standard_font helvetica_oblique;
    static const standard_font helvetica_bold_oblique;
    static const standard_font times_roman;
    static const standard_font times_bold;
    static const standard_font times_italic;
    static const standard_font times_bold_italic;
    static const standard_font courier;
    static const standard_font courier_bold;
    static const standard_font courier_oblique;
    static const standard_font courier_bold_oblique;
    static const standard_font symbol;
    static const standard_font zapf_dingbats;

    /// Returns the `/BaseFont` name, e.g. `"Helvetica-Bold"`.
    [[nodiscard]] constexpr std::string_view name() const noexcept
    {
        switch (kind_)
        {
            case kind::helvetica:
                return "Helvetica";
            case kind::helvetica_bold:
                return "Helvetica-Bold";
            case kind::helvetica_oblique:
                return "Helvetica-Oblique";
            case kind::helvetica_bold_oblique:
                return "Helvetica-BoldOblique";
            case kind::times_roman:
                return "Times-Roman";
            case kind::times_bold:
                return "Times-Bold";
            case kind::times_italic:
                return "Times-Italic";
            case kind::times_bold_italic:
                return "Times-BoldItalic";
            case kind::courier:
                return "Courier";
            case kind::courier_bold:
                return "Courier-Bold";
            case kind::courier_oblique:
                return "Courier-Oblique";
            case kind::courier_bold_oblique:
                return "Courier-BoldOblique";
            case kind::symbol:
                return "Symbol";
            case kind::zapf_dingbats:
                return "ZapfDingbats";
        }

        return {};
    }

    /// Returns `true` for the twelve text fonts. `Symbol` and `ZapfDingbats`
    /// use their own built-in encodings and return `false`.
    [[nodiscard]] constexpr bool is_latin_standard() const noexcept
    {
        return kind_ != kind::symbol && kind_ != kind::zapf_dingbats;
    }

    /// Returns `true` for `Symbol` and `ZapfDingbats`.
    [[nodiscard]] constexpr bool is_symbolic() const noexcept
    {
        return !is_latin_standard();
    }

    /// Returns the encoding matching the font's built-in encoding:
    /// `StandardEncoding` for the Latin text fonts, empty for the symbolic
    /// ones (which use their own built-in encoding).
    [[nodiscard]] constexpr std::string_view default_encoding() const noexcept
    {
        return is_latin_standard() ? std::string_view{"StandardEncoding"} : std::string_view{};
    }

    /// Returns the kind for `switch` statements.
    [[nodiscard]] constexpr kind get_kind() const noexcept
    {
        return kind_;
    }

    /// Matches a `/BaseFont` name, ignoring a subset prefix (`ABCDEF+`).
    [[nodiscard]] static constexpr std::optional<standard_font>
    from_name(std::string_view name) noexcept
    {
        const auto base_name = strip_subset_prefix(name);

        if (base_name == "Helvetica")
            return standard_font{kind::helvetica};
        if (base_name == "Helvetica-Bold")
            return standard_font{kind::helvetica_bold};
        if (base_name == "Helvetica-Oblique")
            return standard_font{kind::helvetica_oblique};
        if (base_name == "Helvetica-BoldOblique")
            return standard_font{kind::helvetica_bold_oblique};
        if (base_name == "Times-Roman")
            return standard_font{kind::times_roman};
        if (base_name == "Times-Bold")
            return standard_font{kind::times_bold};
        if (base_name == "Times-Italic")
            return standard_font{kind::times_italic};
        if (base_name == "Times-BoldItalic")
            return standard_font{kind::times_bold_italic};
        if (base_name == "Courier")
            return standard_font{kind::courier};
        if (base_name == "Courier-Bold")
            return standard_font{kind::courier_bold};
        if (base_name == "Courier-Oblique")
            return standard_font{kind::courier_oblique};
        if (base_name == "Courier-BoldOblique")
            return standard_font{kind::courier_bold_oblique};
        if (base_name == "Symbol")
            return standard_font{kind::symbol};
        if (base_name == "ZapfDingbats")
            return standard_font{kind::zapf_dingbats};

        return std::nullopt;
    }

    friend constexpr bool operator==(standard_font lhs, standard_font rhs) = default;

private:
    static constexpr std::size_t subset_prefix_length = 6;

    /// Returns `name` without a `ABCDEF+` subset prefix, or `name` unchanged when
    /// no such prefix is present.
    [[nodiscard]] static constexpr std::string_view
    strip_subset_prefix(std::string_view name) noexcept
    {
        if (name.size() <= subset_prefix_length || name[subset_prefix_length] != '+')
            return name;

        for (std::size_t i = 0; i < subset_prefix_length; ++i)
        {
            if (name[i] < 'A' || name[i] > 'Z')
                return name;
        }

        return name.substr(subset_prefix_length + 1);
    }

    kind kind_;
};

inline constexpr standard_font standard_font::helvetica{standard_font::kind::helvetica};
inline constexpr standard_font standard_font::helvetica_bold{standard_font::kind::helvetica_bold};
inline constexpr standard_font standard_font::helvetica_oblique{
    standard_font::kind::helvetica_oblique};
inline constexpr standard_font standard_font::helvetica_bold_oblique{
    standard_font::kind::helvetica_bold_oblique};
inline constexpr standard_font standard_font::times_roman{standard_font::kind::times_roman};
inline constexpr standard_font standard_font::times_bold{standard_font::kind::times_bold};
inline constexpr standard_font standard_font::times_italic{standard_font::kind::times_italic};
inline constexpr standard_font standard_font::times_bold_italic{
    standard_font::kind::times_bold_italic};
inline constexpr standard_font standard_font::courier{standard_font::kind::courier};
inline constexpr standard_font standard_font::courier_bold{standard_font::kind::courier_bold};
inline constexpr standard_font standard_font::courier_oblique{standard_font::kind::courier_oblique};
inline constexpr standard_font standard_font::courier_bold_oblique{
    standard_font::kind::courier_bold_oblique};
inline constexpr standard_font standard_font::symbol{standard_font::kind::symbol};
inline constexpr standard_font standard_font::zapf_dingbats{standard_font::kind::zapf_dingbats};
} // namespace ripper::pdf::core
