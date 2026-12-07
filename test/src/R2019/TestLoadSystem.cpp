#include <doctest.h>
#include "LoadSystemHarness.h"

namespace slxio
{
    TEST_CASE("LoadSystem load a simulink 2019 model test")
    {
        CHECK(LoadSystemHarness("R2019a", "TestAsset1.slx"));
        CHECK(LoadSystemHarness("R2019a", "TestAsset2.slx"));
        CHECK(LoadSystemHarness("R2019a", "TestAsset19.slx"));
    }

}; // namespace slxio