#include "ripper/pdf/core/document/catalog/pages/page/resource/font_resources.hpp"

#include "ripper/pdf/core/document.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/resource/page_resources.hpp"
#include "ripper/pdf/core/document/font/font.hpp"
#include "ripper/pdf/core/document/object/helpers/indirect_object.hpp"
#include "ripper/pdf/core/document/object/object.hpp"
#include "ripper/pdf/core/exceptions/exception.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <utility>

namespace ripper::pdf::core
{
font_resources::font_resources(object& fonts, indirect_object& owner) noexcept
    : direct_object_view(fonts, owner)
{
}

font_resources font_resources::ensure(page_resources& resources)
{
    auto& doc = resources.document();
    auto& entry = resources.value();

    if (entry.is_null())
        entry = object{dictionary_object{}};

    auto* resources_dict = entry.as_dictionary();
    if (resources_dict == nullptr && entry.is_indirect_reference())
    {
        const auto* resolved = doc.resolve_object_deep(&entry);
        if (resolved != nullptr && resolved->is_dictionary())
        {
            entry = object{*resolved->as_dictionary()};
            resources_dict = entry.as_dictionary();
        }
    }

    if (resources_dict == nullptr)
        throw logic_exception{"Page /Resources must be a dictionary"};

    auto* font_entry = resources_dict->get("Font");
    if (font_entry == nullptr || font_entry->is_null())
    {
        resources_dict->set("Font", object{dictionary_object{}});
        font_entry = resources_dict->get("Font");
    }

    auto* fonts = font_entry->as_dictionary();
    if (fonts == nullptr && font_entry->is_indirect_reference())
    {
        const auto* resolved = doc.resolve_object_deep(font_entry);
        if (resolved != nullptr && resolved->is_dictionary())
        {
            *font_entry = object{*resolved->as_dictionary()};
            fonts = font_entry->as_dictionary();
        }
    }

    if (fonts == nullptr)
        throw logic_exception{"Page /Font must be a dictionary"};

    return font_resources{*font_entry, resources.owner()};
}

bool font_resources::empty() const
{
    return entries().empty();
}

bool font_resources::has(std::string_view name) const
{
    return entries().contains(std::string{name});
}

std::optional<registered_font> font_resources::get(std::string_view name)
{
    auto* entry = entries().get(std::string{name});
    if (entry == nullptr)
        return std::nullopt;

    auto value = make_font(*entry);

    return registered_font{std::string{name}, std::move(value)};
}

registered_font font_resources::add(font value)
{
    auto name = next_name(entries());

    return set(name, value);
}

registered_font font_resources::set(std::string_view name, font value)
{
    auto key = std::string{name};

    if (value.is_indirect())
    {
        entries().set(key, object{value.view().owner().identity().reference()});
    }
    else
    {
        entries().set(key, value.view().value().clone());
    }

    auto* entry = entries().get(key);
    if (entry == nullptr)
        throw logic_exception{"Font resource could not be registered"};

    auto stored = make_font(*entry);

    return registered_font{std::move(key), std::move(stored)};
}

void font_resources::remove(std::string_view name)
{
    entries().remove(std::string{name});
}

void font_resources::clear()
{
    entries().entries().clear();
}

const dictionary_object& font_resources::entries() const
{
    const auto* fonts = value().as_dictionary();
    if (fonts == nullptr)
        throw logic_exception{"Page /Font must be a dictionary"};

    return *fonts;
}

dictionary_object& font_resources::entries()
{
    auto* fonts = value().as_dictionary();
    if (fonts == nullptr)
        throw logic_exception{"Page /Font must be a dictionary"};

    return *fonts;
}

font font_resources::make_font(object& entry)
{
    if (entry.is_dictionary())
        return font{entry, owner()};

    if (entry.is_indirect_reference())
    {
        auto* resolved = document().resolve_object(*entry.as_indirect_reference());
        if (resolved != nullptr && resolved->content().is_dictionary())
            return font{*resolved};
    }

    throw logic_exception{"Font resource must be a dictionary or a reference to one"};
}

std::string font_resources::next_name(const dictionary_object& entries)
{
    for (std::size_t suffix = 1;; ++suffix)
    {
        auto candidate = "F" + std::to_string(suffix);

        if (!entries.contains(candidate))
            return candidate;
    }
}
} // namespace ripper::pdf::core
