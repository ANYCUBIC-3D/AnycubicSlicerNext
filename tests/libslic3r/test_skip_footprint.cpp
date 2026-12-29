#include <catch2/catch.hpp>
#include "libslic3r/SkipFootprint.hpp"

TEST_CASE("Assembly footprints require clearance and unique island ownership", "[gcode]")
{
    using Slic3r::SkipFootprint;
    SkipFootprint parts[] = {{-20, -10, -5, 10}, {0, -10, 15, 10}, {0, 15, 15, 30}};
    CHECK(parts[0].separate(parts[1]));
    CHECK(parts[1].separate(parts[2]));
    CHECK_FALSE(parts[0].separate({-4, -5, 1, 2}));
    CHECK(SkipFootprint::owner(parts, 3, {-20.1, -8, -6, 8}) == 0);
    CHECK(SkipFootprint::owner(parts, 3, {3, 2, 4, 3}) == 1);
    CHECK(SkipFootprint::owner(parts, 3, {2, 17, 8, 22}) == 2);
    CHECK(SkipFootprint::owner(parts, 3, {-8, 0, 3, 2}) == -1);
    parts[0] = parts[1];
    CHECK(SkipFootprint::owner(parts, 3, {3, 2, 4, 3}) == -1);
}
