#pragma once

#include "ripper/pdf/core/document.hpp"
#include "ripper/pdf/core/document/catalog/pages/page/page.hpp"
#include "ripper/pdf/core/document/object/stream_object.hpp"
#include "test_fixture.hpp"

#include <catch2/catch_test_macros.hpp>
#include <string>

namespace ripper::pdf::core
{
inline std::string decoded_text(const stream_object& source)
{
    const auto decoded = source.decode();
    const auto bytes = decoded.bytes();

    return {reinterpret_cast<const char*>(bytes.data()), bytes.size()};
}

class writer_document
{
public:
    writer_document() : doc_{document::create(file_.path())} {}

    [[nodiscard]] page first_page()
    {
        auto pages = doc_.catalog().pages();
        (void)pages.append_page();

        auto added = pages.page(0);
        REQUIRE(added.has_value());
        return *added;
    }

    [[nodiscard]] document& doc()
    {
        return doc_;
    }

private:
    test_fixture::scoped_temp_file file_{"pdf_ripper_core_font_test.pdf"};
    document doc_;
};
} // namespace ripper::pdf::core
