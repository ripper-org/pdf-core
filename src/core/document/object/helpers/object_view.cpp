#include "ripper/pdf/core/document/object/helpers/object_view.hpp"

#include "ripper/pdf/core/document.hpp"

#include <utility>

namespace ripper::pdf::core
{
object_view::object_view(direct_object_view view) noexcept : view_{std::move(view)} {}

object_view::object_view(indirect_object_view view) noexcept : view_{std::move(view)} {}

object_view::object_view(indirect_object& obj) noexcept : view_{indirect_object_view{obj}} {}

object& object_view::value() noexcept
{
    if (auto* direct = std::get_if<direct_object_view>(&view_))
        return direct->value();

    return std::get_if<indirect_object_view>(&view_)->obj().content();
}

const object& object_view::value() const noexcept
{
    if (const auto* direct = std::get_if<direct_object_view>(&view_))
        return direct->value();

    return std::get_if<indirect_object_view>(&view_)->obj().content();
}

document& object_view::document() const
{
    if (const auto* view = as_indirect())
        return view->obj().identity().owner();

    return as_direct()->document();
}

indirect_object& object_view::owner() noexcept
{
    if (auto* direct = std::get_if<direct_object_view>(&view_))
        return direct->owner();

    return std::get_if<indirect_object_view>(&view_)->obj();
}

const indirect_object& object_view::owner() const noexcept
{
    if (const auto* direct = std::get_if<direct_object_view>(&view_))
        return direct->owner();

    return std::get_if<indirect_object_view>(&view_)->obj();
}

bool object_view::is_indirect() const noexcept
{
    return std::holds_alternative<indirect_object_view>(view_);
}

std::variant<direct_object_view, indirect_object_view>& object_view::underlying() noexcept
{
    return view_;
}

const std::variant<direct_object_view, indirect_object_view>&
object_view::underlying() const noexcept
{
    return view_;
}

indirect_object_view* object_view::as_indirect() noexcept
{
    return std::get_if<indirect_object_view>(&view_);
}

const indirect_object_view* object_view::as_indirect() const noexcept
{
    return std::get_if<indirect_object_view>(&view_);
}

direct_object_view* object_view::as_direct() noexcept
{
    return std::get_if<direct_object_view>(&view_);
}

const direct_object_view* object_view::as_direct() const noexcept
{
    return std::get_if<direct_object_view>(&view_);
}
} // namespace ripper::pdf::core
