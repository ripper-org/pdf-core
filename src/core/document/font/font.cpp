#include "ripper/pdf/core/document/font/font.hpp"

#include "ripper/pdf/core/document/object/helpers/indirect_object.hpp"
#include "ripper/pdf/core/document/object/object.hpp"
#include "ripper/pdf/core/exceptions/exception.hpp"

#include <string_view>

namespace ripper::pdf::core
{
font::font(indirect_object& obj) : indirect_object_view(obj)
{
    if (obj.content().as_dictionary() == nullptr)
        throw logic_exception{"Font object must be a dictionary"};
}

font_face font::face() const
{
    return font_face::from(dictionary());
}

const dictionary_object& font::dictionary() const
{
    const auto* dict = obj().content().as_dictionary();
    if (dict == nullptr)
        throw logic_exception{"Font object must be a dictionary"};

    return *dict;
}

dictionary_object& font::dictionary()
{
    auto* dict = obj().content().as_dictionary();
    if (dict == nullptr)
        throw logic_exception{"Font object must be a dictionary"};

    return *dict;
}

std::string_view font::subtype() const
{
    const auto* subtype_entry = dictionary().get_name("Subtype");

    return subtype_entry == nullptr ? std::string_view{} : std::string_view{subtype_entry->value};
}

std::string_view font::base_font() const
{
    const auto* base_font_entry = dictionary().get_name("BaseFont");

    return base_font_entry == nullptr ? std::string_view{}
                                      : std::string_view{base_font_entry->value};
}

std::optional<std::string_view> font::name() const
{
    const auto* name_entry = dictionary().get_name("Name");
    if (name_entry == nullptr)
        return std::nullopt;

    return std::string_view{name_entry->value};
}

bool font::is_composite() const
{
    return subtype() == "Type0";
}

bool font::is_standard() const
{
    return standard().has_value();
}

std::optional<standard_font> font::standard() const
{
    return standard_font::from_name(base_font());
}
} // namespace ripper::pdf::core
