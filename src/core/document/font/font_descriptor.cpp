#include "ripper/pdf/core/document/font/font_descriptor.hpp"

#include "ripper/pdf/core/document/object/object.hpp"
#include "ripper/pdf/core/exceptions/exception.hpp"

#include <utility>

namespace ripper::pdf::core
{
font_descriptor::font_descriptor(object_view view) : view_{std::move(view)}
{
    if (view_.value().as_dictionary() == nullptr)
        throw logic_exception{"Font descriptor must be a dictionary"};
}

object_view& font_descriptor::view() noexcept
{
    return view_;
}

const object_view& font_descriptor::view() const noexcept
{
    return view_;
}

dictionary_object& font_descriptor::dictionary()
{
    auto* dict = view_.value().as_dictionary();
    if (dict == nullptr)
        throw logic_exception{"Font descriptor must be a dictionary"};

    return *dict;
}

const dictionary_object& font_descriptor::dictionary() const
{
    const auto* dict = view_.value().as_dictionary();
    if (dict == nullptr)
        throw logic_exception{"Font descriptor must be a dictionary"};

    return *dict;
}

double font_descriptor::missing_width() const
{
    const auto* entry = dictionary().get_number("MissingWidth");

    return entry == nullptr ? 0.0 : entry->as_real();
}

bool font_descriptor::is_embedded() const
{
    const auto& entries = dictionary();

    return entries.contains("FontFile") || entries.contains("FontFile2") ||
           entries.contains("FontFile3");
}
} // namespace ripper::pdf::core
