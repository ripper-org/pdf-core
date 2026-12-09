#pragma once

#include "ripper/pdf/core/document/object/helpers/direct_object_view.hpp"
#include "ripper/pdf/core/document/object/helpers/indirect_object_view.hpp"

#include <variant>

namespace ripper::pdf::core
{
class document;

/// Non-owning view over a PDF object, independent of its representation.
///
/// A PDF entity can be held either as its own indirect object (with an identity
/// in the cross-reference table) or as a direct value inside another indirect
/// object. `object_view` wraps both cases behind one interface so that
/// high-level entities do not need to care which representation the document
/// used.
///
/// The wrapped view must outlive this object. When the underlying representation
/// is indirect, revision rebinding remains available through
/// `indirect_object_view`; it is deliberately not forwarded here.
class object_view
{
public:
    /// Wraps a direct object view.
    object_view(direct_object_view view) noexcept;

    /// Wraps an indirect object view.
    object_view(indirect_object_view view) noexcept;

    /// Wraps an indirect object directly.
    explicit object_view(indirect_object& obj) noexcept;

    /// Returns the viewed PDF object.
    [[nodiscard]] object& value() noexcept;

    /// Returns the viewed PDF object.
    [[nodiscard]] const object& value() const noexcept;

    /// Returns the document that owns the viewed object.
    [[nodiscard]] document& document() const;

    /// Returns the indirect object that carries the viewed value.
    ///
    /// For a direct value this is the object that owns the slot; for an indirect
    /// value it is the viewed object itself.
    [[nodiscard]] indirect_object& owner() noexcept;

    /// Returns the indirect object that carries the viewed value.
    [[nodiscard]] const indirect_object& owner() const noexcept;

    /// Returns `true` when the value is held in an indirect object.
    [[nodiscard]] bool is_indirect() const noexcept;

    /// Returns the wrapped variant, for low-level operations.
    [[nodiscard]] std::variant<direct_object_view, indirect_object_view>& underlying() noexcept;

    /// Returns the wrapped variant, for low-level operations.
    [[nodiscard]] const std::variant<direct_object_view, indirect_object_view>&
    underlying() const noexcept;

    /// Returns the underlying indirect view, or `nullptr` when this is direct.
    [[nodiscard]] indirect_object_view* as_indirect() noexcept;

    /// Returns the underlying indirect view, or `nullptr` when this is direct.
    [[nodiscard]] const indirect_object_view* as_indirect() const noexcept;

    /// Returns the underlying direct view, or `nullptr` when this is indirect.
    [[nodiscard]] direct_object_view* as_direct() noexcept;

    /// Returns the underlying direct view, or `nullptr` when this is indirect.
    [[nodiscard]] const direct_object_view* as_direct() const noexcept;

private:
    std::variant<direct_object_view, indirect_object_view> view_;
};
} // namespace ripper::pdf::core
