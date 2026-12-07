#pragma once

#include "ripper/pdf/core/document/geometry/rect.hpp"

namespace ripper::pdf::core
{
/// Orientation applied to a named page size when deriving a /MediaBox.
enum class page_orientation
{
    portrait,
    landscape
};

/// The rectangle used as a page's /MediaBox (ISO 32000-1 §7.9.5).
///
/// A /MediaBox is an inheritable page-tree attribute, but its value is simply a
/// rectangle. This value object pairs that rectangle with the common named page
/// sizes, so callers can write `media_box::a4()` instead of rebuilding the
/// dimensions by hand. Custom boxes are constructed from a `geometry::rect`.
///
/// ```cpp
/// media_box::a4().rect();                         // {0, 0, 595, 842}
/// media_box::letter(page_orientation::landscape); // {0, 0, 792, 612}
/// media_box{geometry::rect{0, 0, 200, 300}};      // custom box
/// ```
class media_box
{
public:
    /// Constructs an A4 box ({0, 0, 595, 842}).
    [[nodiscard]] constexpr media_box() noexcept : rect_{0.0, 0.0, 595.0, 842.0} {}

    /// Constructs a box from an arbitrary rectangle.
    [[nodiscard]] constexpr explicit media_box(geometry::rect box) noexcept : rect_{box} {}

    /// ISO A3, 297 × 420 mm.
    [[nodiscard]] static constexpr media_box
    a3(page_orientation orientation = page_orientation::portrait) noexcept
    {
        return make(842.0, 1191.0, orientation);
    }

    /// ISO A4, 210 × 297 mm.
    [[nodiscard]] static constexpr media_box
    a4(page_orientation orientation = page_orientation::portrait) noexcept
    {
        return make(595.0, 842.0, orientation);
    }

    /// ISO A5, 148 × 210 mm.
    [[nodiscard]] static constexpr media_box
    a5(page_orientation orientation = page_orientation::portrait) noexcept
    {
        return make(420.0, 595.0, orientation);
    }

    /// ISO A6, 105 × 148 mm.
    [[nodiscard]] static constexpr media_box
    a6(page_orientation orientation = page_orientation::portrait) noexcept
    {
        return make(298.0, 420.0, orientation);
    }

    /// US Letter, 8.5 × 11 in.
    [[nodiscard]] static constexpr media_box
    letter(page_orientation orientation = page_orientation::portrait) noexcept
    {
        return make(612.0, 792.0, orientation);
    }

    /// US Legal, 8.5 × 14 in.
    [[nodiscard]] static constexpr media_box
    legal(page_orientation orientation = page_orientation::portrait) noexcept
    {
        return make(612.0, 1008.0, orientation);
    }

    /// US Tabloid, 11 × 17 in.
    [[nodiscard]] static constexpr media_box
    tabloid(page_orientation orientation = page_orientation::portrait) noexcept
    {
        return make(792.0, 1224.0, orientation);
    }

    /// Returns the underlying rectangle.
    [[nodiscard]] constexpr geometry::rect rect() const noexcept
    {
        return rect_;
    }

    /// Returns the box width in PDF points.
    [[nodiscard]] constexpr double width() const noexcept
    {
        return rect_.width;
    }

    /// Returns the box height in PDF points.
    [[nodiscard]] constexpr double height() const noexcept
    {
        return rect_.height;
    }

    friend constexpr bool operator==(const media_box& lhs, const media_box& rhs) = default;

private:
    /// Builds an origin-anchored box, swapping the extents for landscape.
    [[nodiscard]] static constexpr media_box make(double width, double height,
                                                  page_orientation orientation) noexcept
    {
        if (orientation == page_orientation::landscape)
            return media_box{geometry::rect{0.0, 0.0, height, width}};

        return media_box{geometry::rect{0.0, 0.0, width, height}};
    }

    geometry::rect rect_;
};
} // namespace ripper::pdf::core
