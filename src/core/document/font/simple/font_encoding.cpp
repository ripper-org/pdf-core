#include "ripper/pdf/core/document/font/simple/font_encoding.hpp"

#include "ripper/pdf/core/document/object/object.hpp"

#include <string_view>

namespace ripper::pdf::core
{
bool font_encoding::empty() const noexcept
{
    return value_ == nullptr || value_->is_null();
}

bool font_encoding::is_name() const noexcept
{
    return value_ != nullptr && value_->is_name();
}

bool font_encoding::is_dictionary() const noexcept
{
    return value_ != nullptr && value_->is_dictionary();
}

std::string_view font_encoding::name() const noexcept
{
    if (!is_name())
        return {};

    return value_->as_name()->value;
}

std::string_view font_encoding::base_encoding() const noexcept
{
    const auto* dictionary = is_dictionary() ? value_->as_dictionary() : nullptr;
    if (dictionary == nullptr)
        return {};

    const auto* base = dictionary->get_name("BaseEncoding");

    return base == nullptr ? std::string_view{} : std::string_view{base->value};
}

const array_object* font_encoding::differences() const noexcept
{
    const auto* dictionary = is_dictionary() ? value_->as_dictionary() : nullptr;
    if (dictionary == nullptr)
        return nullptr;

    return dictionary->get_array("Differences");
}

const object* font_encoding::value() const noexcept
{
    return value_;
}
} // namespace ripper::pdf::core
