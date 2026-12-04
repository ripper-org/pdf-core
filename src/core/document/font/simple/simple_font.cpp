#include "ripper/pdf/core/document/font/simple/simple_font.hpp"

#include "ripper/pdf/core/document/object/object.hpp"
#include "ripper/pdf/core/exceptions/exception.hpp"

#include <cstddef>
#include <cstdint>
#include <string>

namespace ripper::pdf::core
{
namespace
{
[[nodiscard]] bool is_simple_subtype(std::string_view subtype) noexcept
{
    return subtype == "Type1" || subtype == "MMType1" || subtype == "TrueType" ||
           subtype == "Type3";
}
} // namespace

simple_font::simple_font(indirect_object& obj) : font(obj)
{
    if (!is_simple_subtype(subtype()))
        throw logic_exception{"Not a simple font subtype: " + std::string{subtype()}};
}

simple_font::simple_font(indirect_object& obj, std::initializer_list<std::string_view> allowed)
    : font(obj)
{
    for (const auto candidate : allowed)
    {
        if (subtype() == candidate)
            return;
    }

    throw logic_exception{"Unexpected font subtype: " + std::string{subtype()}};
}

std::optional<std::int64_t> simple_font::first_char() const
{
    const auto* first_char_entry = dictionary().get_number("FirstChar");
    if (first_char_entry == nullptr)
        return std::nullopt;

    return first_char_entry->as_integer();
}

std::optional<std::int64_t> simple_font::last_char() const
{
    const auto* last_char_entry = dictionary().get_number("LastChar");
    if (last_char_entry == nullptr)
        return std::nullopt;

    return last_char_entry->as_integer();
}

std::optional<std::span<const object>> simple_font::widths() const
{
    const auto* widths_entry = dictionary().get_array("Widths");
    if (widths_entry == nullptr)
        return std::nullopt;

    return std::span<const object>{widths_entry->items()};
}

std::optional<double> simple_font::width(std::uint8_t code) const
{
    const auto first = first_char();
    const auto entries = widths();
    if (!first.has_value() || !entries.has_value())
        return std::nullopt;

    const auto index = static_cast<std::int64_t>(code) - *first;
    if (index < 0 || static_cast<std::size_t>(index) >= entries->size())
        return std::nullopt;

    const auto* width_entry = (*entries)[static_cast<std::size_t>(index)].as_number();
    if (width_entry == nullptr)
        return std::nullopt;

    return width_entry->as_real();
}

font_encoding simple_font::encoding() const
{
    return font_encoding{dictionary().get("Encoding")};
}
} // namespace ripper::pdf::core
