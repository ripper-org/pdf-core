#include "ripper/pdf/core/document/font/font.hpp"

#include "core/document/font/standard_metrics.hpp"
#include "ripper/pdf/core/document.hpp"
#include "ripper/pdf/core/document/font/simple/font_encoding.hpp"
#include "ripper/pdf/core/document/object/object.hpp"
#include "ripper/pdf/core/exceptions/exception.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace ripper::pdf::core
{
namespace
{
[[nodiscard]] bool has_font_file(const dictionary_object& descriptor)
{
    return descriptor.contains("FontFile") || descriptor.contains("FontFile2") ||
           descriptor.contains("FontFile3");
}
} // namespace

font::font(object_view view) : view_{std::move(view)}
{
    if (view_.value().as_dictionary() == nullptr)
        throw logic_exception{"Font object must be a dictionary"};
}

font::font(indirect_object& obj) : font{object_view{obj}} {}

font::font(object& value, indirect_object& owner)
    : font{object_view{direct_object_view{value, owner}}}
{
}

object_view& font::view() noexcept
{
    return view_;
}

const object_view& font::view() const noexcept
{
    return view_;
}

bool font::is_indirect() const noexcept
{
    return view_.is_indirect();
}

document& font::document() const
{
    return view_.document();
}

dictionary_object& font::dictionary()
{
    auto* dict = view_.value().as_dictionary();
    if (dict == nullptr)
        throw logic_exception{"Font object must be a dictionary"};

    return *dict;
}

const dictionary_object& font::dictionary() const
{
    const auto* dict = view_.value().as_dictionary();
    if (dict == nullptr)
        throw logic_exception{"Font object must be a dictionary"};

    return *dict;
}

std::string_view font::subtype() const
{
    const auto* entry = dictionary().get_name("Subtype");

    return entry == nullptr ? std::string_view{} : std::string_view{entry->value};
}

std::string_view font::base_font() const
{
    const auto* entry = dictionary().get_name("BaseFont");

    return entry == nullptr ? std::string_view{} : std::string_view{entry->value};
}

std::optional<std::string_view> font::name() const
{
    const auto* entry = dictionary().get_name("Name");
    if (entry == nullptr)
        return std::nullopt;

    return std::string_view{entry->value};
}

font::font_kind font::kind() const
{
    const auto value = subtype();

    if (value == "Type1")
        return font_kind::type1;
    if (value == "MMType1")
        return font_kind::mm_type1;
    if (value == "TrueType")
        return font_kind::true_type;
    if (value == "Type0")
        return font_kind::type0;
    if (value == "Type3")
        return font_kind::type3;

    return font_kind::unknown;
}

std::string_view font::encoding() const
{
    const font_encoding encoding{dictionary().get("Encoding")};

    if (!encoding.name().empty())
        return encoding.name();

    return encoding.base_encoding();
}

const dictionary_object* font::resolve_dictionary(const object* value) const
{
    if (value == nullptr)
        return nullptr;

    if (value->is_indirect_reference())
    {
        auto* resolved = document().resolve_object(*value->as_indirect_reference());
        if (resolved == nullptr)
            return nullptr;

        value = &resolved->content();
    }

    return value->as_dictionary();
}

const dictionary_object* font::descriptor_dictionary() const
{
    if (kind() != font_kind::type0)
        return resolve_dictionary(dictionary().get("FontDescriptor"));

    const auto& dict = dictionary();

    const object* descendants = dict.get("DescendantFonts");
    if (descendants != nullptr && descendants->is_indirect_reference())
    {
        auto* resolved = document().resolve_object(*descendants->as_indirect_reference());
        descendants = resolved == nullptr ? nullptr : &resolved->content();
    }

    const auto* array = descendants == nullptr ? nullptr : descendants->as_array();
    if (array == nullptr || array->empty())
        return nullptr;

    const auto* descendant = resolve_dictionary(&(*array)[0]);
    if (descendant == nullptr)
        return nullptr;

    return resolve_dictionary(descendant->get("FontDescriptor"));
}

object* font::descriptor_entry()
{
    if (kind() != font_kind::type0)
        return dictionary().get("FontDescriptor");

    object* descendants = dictionary().get("DescendantFonts");
    if (descendants != nullptr && descendants->is_indirect_reference())
    {
        auto* resolved = document().resolve_object(*descendants->as_indirect_reference());
        descendants = resolved == nullptr ? nullptr : &resolved->content();
    }

    auto* array = descendants == nullptr ? nullptr : descendants->as_array();
    if (array == nullptr || array->empty())
        return nullptr;

    object* descendant = &(*array)[0];
    if (descendant->is_indirect_reference())
    {
        auto* resolved = document().resolve_object(*descendant->as_indirect_reference());
        descendant = resolved == nullptr ? nullptr : &resolved->content();
    }

    auto* descendant_dict = descendant == nullptr ? nullptr : descendant->as_dictionary();

    return descendant_dict == nullptr ? nullptr : descendant_dict->get("FontDescriptor");
}

std::optional<font_descriptor> font::descriptor()
{
    object* entry = descriptor_entry();
    if (entry == nullptr || entry->is_null())
        return std::nullopt;

    if (entry->is_dictionary())
        return font_descriptor{object_view{direct_object_view{*entry, view_.owner()}}};

    if (entry->is_indirect_reference())
    {
        auto* resolved = document().resolve_object(*entry->as_indirect_reference());
        if (resolved != nullptr && resolved->content().is_dictionary())
            return font_descriptor{object_view{indirect_object_view{*resolved}}};
    }

    return std::nullopt;
}

double font::missing_width() const
{
    const auto* descriptor = descriptor_dictionary();
    if (descriptor == nullptr)
        return 0.0;

    const auto* entry = descriptor->get_number("MissingWidth");

    return entry == nullptr ? 0.0 : entry->as_real();
}

bool font::is_embedded() const
{
    if (kind() == font_kind::type3)
        return dictionary().contains("CharProcs");

    const auto* descriptor = descriptor_dictionary();

    return descriptor != nullptr && has_font_file(*descriptor);
}

double font::raw_simple_width(std::uint8_t code) const
{
    const auto& dict = dictionary();

    if (const auto* widths = dict.get_array("Widths"); widths != nullptr)
    {
        const auto* first_char = dict.get_number("FirstChar");
        if (first_char == nullptr)
            return missing_width();

        const auto index = static_cast<std::int64_t>(code) - first_char->as_integer();
        if (index < 0 || static_cast<std::size_t>(index) >= widths->size())
            return missing_width();

        const auto* width = (*widths)[static_cast<std::size_t>(index)].as_number();

        return width == nullptr ? missing_width() : width->as_real();
    }

    if (const auto recognized = standard(); recognized.has_value())
        return standard_glyph_width(*recognized, encoding(), code);

    return missing_width();
}

double font::glyph_scale() const
{
    if (kind() == font_kind::type3)
    {
        const auto* matrix = dictionary().get_array("FontMatrix");
        if (matrix != nullptr && !matrix->empty())
        {
            const auto* scale = (*matrix)[0].as_number();
            if (scale != nullptr)
                return scale->as_real();
        }

        return 0.001;
    }

    return 0.001;
}

double font::glyph_width(std::uint32_t code) const
{
    switch (kind())
    {
        case font_kind::type1:
        case font_kind::mm_type1:
        case font_kind::true_type:
        case font_kind::type3:
            if (code > 0xFF)
                return 0.0;

            return raw_simple_width(static_cast<std::uint8_t>(code)) * glyph_scale();

        case font_kind::type0:
            throw logic_exception{"Composite font measurement is not implemented"};

        case font_kind::unknown:
            break;
    }

    throw logic_exception{"Unsupported font subtype: " + std::string{subtype()}};
}

double font::measure(std::string_view text, double font_size) const
{
    switch (kind())
    {
        case font_kind::type1:
        case font_kind::mm_type1:
        case font_kind::true_type:
        case font_kind::type3:
        {
            double total = 0.0;
            for (const char character : text)
                total += raw_simple_width(
                    static_cast<std::uint8_t>(static_cast<unsigned char>(character)));

            return total * glyph_scale() * font_size;
        }

        case font_kind::type0:
            throw logic_exception{"Composite font measurement is not implemented"};

        case font_kind::unknown:
            break;
    }

    throw logic_exception{"Unsupported font subtype: " + std::string{subtype()}};
}

bool font::is_composite() const
{
    return kind() == font_kind::type0;
}

bool font::is_standard() const
{
    return standard().has_value();
}

bool font::is_latin_standard() const
{
    const auto recognized = standard();

    return recognized.has_value() && recognized->is_latin_standard();
}

bool font::is_symbolic() const
{
    const auto recognized = standard();

    return recognized.has_value() && recognized->is_symbolic();
}

std::optional<standard_font> font::standard() const
{
    return standard_font::from_name(base_font());
}
} // namespace ripper::pdf::core
