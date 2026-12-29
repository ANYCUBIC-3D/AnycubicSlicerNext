#pragma once

namespace Slic3r {
// Millimetres in the centered slicing frame. Require a gap even after allowing
// small contour offsets. Reject ambiguous islands instead of guessing.
struct SkipFootprint
{
    double left, bottom, right, top;

    bool separate(const SkipFootprint &b) const
    {
        return right + 1.0 < b.left || b.right + 1.0 < left ||
               top + 1.0 < b.bottom || b.top + 1.0 < bottom;
    }

    bool contains(const SkipFootprint &b) const
    {
        return left - 0.5 <= b.left && bottom - 0.5 <= b.bottom &&
               right + 0.5 >= b.right && top + 0.5 >= b.top;
    }

    static int owner(const SkipFootprint *parts, int count, const SkipFootprint &island)
    {
        int result = -1;
        for (int i = 0; i < count; ++i) {
            if (parts[i].contains(island)) {
                if (result >= 0)
                    return -1;
                result = i;
            }
        }
        return result;
    }
};
} // namespace Slic3r
