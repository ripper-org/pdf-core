#include "ripper/pdf/core/document/font/simple/type1_font.hpp"

#include "ripper/pdf/core/document.hpp"
#include "ripper/pdf/core/document/object/helpers/indirect_object.hpp"
#include "ripper/pdf/core/document/object/object.hpp"
#include "ripper/pdf/core/document/object_manager.hpp"
#include "ripper/pdf/core/exceptions/exception.hpp"

#include <string>
#include <string_view>
#include <utility>

namespace ripper::pdf::core
{
type1_font::type1_font(indirect_object& obj) : simple_font(obj, {"Type1", "MMType1"}) {}

type1_font type1_font::create_standard(document& doc, standard_font value)
{
    return create_standard(doc, value, value.default_encoding());
}

type1_font type1_font::create_standard(document& doc, standard_font value,
                                       std::string_view encoding)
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
    return type1_font{obj};
}
} // namespace ripper::pdf::core
