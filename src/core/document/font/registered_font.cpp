#include "ripper/pdf/core/document/font/registered_font.hpp"

#include <string>
#include <string_view>
#include <utility>

namespace ripper::pdf::core
{
registered_font::registered_font(std::string name, font value)
    : name_{std::move(name)}, value_{std::move(value)}
{
}

std::string_view registered_font::name() const noexcept
{
    return name_;
}

const font& registered_font::value() const noexcept
{
    return value_;
}

font_face registered_font::face() const
{
    return value_.face();
}

bool registered_font::is_latin_standard() const
{
    return value_.face().is_latin_standard();
}
} // namespace ripper::pdf::core
