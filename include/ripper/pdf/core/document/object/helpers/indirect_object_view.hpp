#pragma once

#include "ripper/pdf/core/document/object/helpers/indirect_object.hpp"

#include <functional>

namespace ripper::pdf::core
{
class document;

/// Non-owning, untyped view over a PDF indirect object.
///
/// This is the base of the high-level view API for PDF entities that have their
/// own identity in the cross-reference table (`catalog`, `pages`, `page`,
/// `content_stream`, `objstm`, …). Because the wrapped value is an indirect
/// object, the view can be rebound to another object and, more importantly, to
/// that object's clone in the active revision.
///
/// Values that live *inside* another indirect object — a dictionary entry or an
/// array element — have no identity of their own and cannot be rebound
/// independently. Those are represented by `direct_object_view` instead; the
/// two view types are deliberately separate.
///
/// The wrapped `indirect_object` must outlive the view.
class indirect_object_view
{
public:
    explicit indirect_object_view(indirect_object& obj) noexcept;

    /// Returns a reference to the underlying indirect_object.
    [[nodiscard]] indirect_object& obj() noexcept;

    /// Returns a const reference to the underlying indirect_object.
    [[nodiscard]] const indirect_object& obj() const noexcept;

    /// Returns the document that owns the viewed object.
    [[nodiscard]] document& document() const;

    /// Rebind this view to a different indirect_object.
    ///
    /// After this call, all operations on this view target `obj`.
    void rebind(indirect_object& obj) noexcept;

    /// Rebind this view to the object's clone in the active (newest) xref section.
    ///
    /// After this call, all modifications through this view affect the active revision
    /// and will be captured during incremental save.
    ///
    /// If the object is already in the active section, this is a no-op.
    ///
    /// @warning The underlying `indirect_object` is replaced by a clone in a different
    /// xref entry. Any raw pointer or reference to the previous indirect_object obtained
    /// before this call (e.g. via `obj()`, `resolve_object()`, or `obj().content()`) is
    /// invalidated and must not be used after the rebind.
    ///
    /// @throws logic_exception if the object cannot be found or cloned.
    void rebind_to_active_revision();

protected:
    std::reference_wrapper<indirect_object> obj_;
};
} // namespace ripper::pdf::core
