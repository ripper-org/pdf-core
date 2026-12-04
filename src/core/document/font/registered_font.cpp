#include "ripper/pdf/core/document/font/registered_font.hpp"

#include <string>
#include <string_view>
#include <utility>

namespace ripper::pdf::core
{
registered_font::registered_font(std::string name, font value)
    : name_{std::move(name)}, value_{value}, face_{value.face()}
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

const font_face& registered_font::face() const noexcept
{
    return face_;
}

bool registered_font::is_latin_standard() const noexcept
{
    return face_.is_latin_standard();
}
} // namespace ripper::pdf::core
