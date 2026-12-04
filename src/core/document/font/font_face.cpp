#include "ripper/pdf/core/document/font/font_face.hpp"

#include "ripper/pdf/core/document/object/object.hpp"

#include <string>
#include <utility>

namespace ripper::pdf::core
{
font_face::font_face(std::string name, std::string subtype, std::string encoding, bool standard,
                     bool latin_standard)
    : name_{std::move(name)}, subtype_{std::move(subtype)}, encoding_{std::move(encoding)},
      standard_{standard}, latin_standard_{latin_standard}
{
}

std::string_view font_face::name() const& noexcept
{
    return name_;
}

std::string_view font_face::subtype() const& noexcept
{
    return subtype_;
}

std::string_view font_face::encoding() const& noexcept
{
    return encoding_;
}

bool font_face::is_standard() const noexcept
{
    return standard_;
}

bool font_face::is_latin_standard() const noexcept
{
    return latin_standard_;
}

bool font_face::is_symbolic() const noexcept
{
    return standard_ && !latin_standard_;
}

bool font_face::is_composite() const noexcept
{
    return subtype_ == "Type0";
}

font_face font_face::from(const dictionary_object& dictionary)
{
    std::string name;
    if (const auto* entry = dictionary.get_name("BaseFont"))
        name = entry->value;

    std::string subtype;
    if (const auto* entry = dictionary.get_name("Subtype"))
        subtype = entry->value;

    std::string encoding;
    if (const auto* entry = dictionary.get_name("Encoding"))
        encoding = entry->value;

    bool standard = false;
    bool latin_standard = false;

    if (const auto recognized = standard_font::from_name(name); recognized.has_value())
    {
        standard = true;
        latin_standard = recognized->is_latin_standard();
    }

    return font_face{std::move(name), std::move(subtype), std::move(encoding), standard,
                     latin_standard};
}

font_face font_face::from(standard_font value)
{
    return font_face{std::string{value.name()}, "Type1", std::string{value.default_encoding()},
                     true, value.is_latin_standard()};
}
} // namespace ripper::pdf::core
