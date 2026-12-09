#include "ripper/pdf/core/document/font/standard_type1_font.hpp"

#include "ripper/pdf/core/document.hpp"
#include "ripper/pdf/core/document/object/object.hpp"
#include "ripper/pdf/core/document/object_manager.hpp"
#include "ripper/pdf/core/exceptions/exception.hpp"

#include <string>
#include <string_view>
#include <utility>

namespace ripper::pdf::core
{
namespace
{
[[nodiscard]] font create_standard(document& doc, standard_font value, std::string_view encoding)
{
    const auto base_font_name = value.name();

    dictionary_object dict;
    dict.set("Type", object{name_object{"Font"}});
    dict.set("Subtype", object{name_object{"Type1"}});
    dict.set("BaseFont", object{name_object{std::string{base_font_name}}});
    dict.set("Name", object{name_object{std::string{base_font_name}}});

    if (!encoding.empty())
        dict.set("Encoding", object{name_object{std::string{encoding}}});

    auto& obj = object_manager::allocate_object(doc, object{std::move(dict)});

    return font{obj};
}
} // namespace

font standard_type1_font::create(document& doc, standard_font value)
{
    return create_standard(doc, value, value.default_encoding());
}

font standard_type1_font::create(document& doc, standard_font value, std::string_view encoding)
{
    return create_standard(doc, value, encoding);
}

font standard_type1_font::helvetica(document& doc)
{
    return create(doc, standard_font::helvetica);
}

font standard_type1_font::helvetica_bold(document& doc)
{
    return create(doc, standard_font::helvetica_bold);
}

font standard_type1_font::helvetica_oblique(document& doc)
{
    return create(doc, standard_font::helvetica_oblique);
}

font standard_type1_font::helvetica_bold_oblique(document& doc)
{
    return create(doc, standard_font::helvetica_bold_oblique);
}

font standard_type1_font::times_roman(document& doc)
{
    return create(doc, standard_font::times_roman);
}

font standard_type1_font::times_bold(document& doc)
{
    return create(doc, standard_font::times_bold);
}

font standard_type1_font::times_italic(document& doc)
{
    return create(doc, standard_font::times_italic);
}

font standard_type1_font::times_bold_italic(document& doc)
{
    return create(doc, standard_font::times_bold_italic);
}

font standard_type1_font::courier(document& doc)
{
    return create(doc, standard_font::courier);
}

font standard_type1_font::courier_bold(document& doc)
{
    return create(doc, standard_font::courier_bold);
}

font standard_type1_font::courier_oblique(document& doc)
{
    return create(doc, standard_font::courier_oblique);
}

font standard_type1_font::courier_bold_oblique(document& doc)
{
    return create(doc, standard_font::courier_bold_oblique);
}

font standard_type1_font::symbol(document& doc)
{
    return create(doc, standard_font::symbol);
}

font standard_type1_font::zapf_dingbats(document& doc)
{
    return create(doc, standard_font::zapf_dingbats);
}
} // namespace ripper::pdf::core
