#include "ripper/pdf/core/document.hpp"
#include "ripper/pdf/core/document/object/helpers/object_view.hpp"
#include "ripper/pdf/core/document/object_manager.hpp"
#include "test_fixture.hpp"

#include <catch2/catch_test_macros.hpp>
#include <utility>

namespace ripper::pdf::core
{
TEST_CASE("object_view wraps indirect and direct objects", "[object_view]")
{
    test_fixture::scoped_temp_file output{"pdf_ripper_core_object_view_test.pdf"};
    auto doc = document::create(output.path());

    dictionary_object dictionary;
    dictionary.set("Name", object{name_object{"Value"}});

    auto& owner = object_manager::allocate_object(doc, object{std::move(dictionary)});

    object_view indirect{owner};
    REQUIRE(indirect.is_indirect());
    REQUIRE(indirect.value().is_dictionary());
    REQUIRE(&indirect.document() == &doc);
    REQUIRE(&indirect.owner() == &owner);
    REQUIRE(indirect.as_indirect() != nullptr);
    REQUIRE(indirect.as_direct() == nullptr);

    dictionary_object direct_dictionary;
    direct_dictionary.set("Name", object{name_object{"Direct"}});
    object direct_slot{std::move(direct_dictionary)};

    object_view direct{direct_object_view{direct_slot, owner}};
    REQUIRE_FALSE(direct.is_indirect());
    REQUIRE(direct.value().is_dictionary());
    REQUIRE(&direct.document() == &doc);
    REQUIRE(&direct.owner() == &owner);
    REQUIRE(direct.as_direct() != nullptr);
    REQUIRE(direct.as_indirect() == nullptr);

    REQUIRE(direct.value().as_dictionary()->get_name("Name")->value == "Direct");
}
} // namespace ripper::pdf::core
