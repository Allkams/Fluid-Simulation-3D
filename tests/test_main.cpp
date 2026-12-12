#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN   // only in test_main.cpp
#include <doctest.h>

#include "config.h"            // brings in glm + cmath (drop if kernels.h gets its own includes)
#include "physics/kernels.h"

TEST_CASE("SmoothingPow2 is zero at the edge of the radius")
{
    for (float radius : {0.1f, 0.5f, 1.0f, 2.0f, 10.0f})
    {
        CAPTURE(radius);   // shows which radius failed
        CHECK(Physics::kernels::SmoothingPow2(radius, radius) == 0.0f);
    }
}