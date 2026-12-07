#include <doctest.h>
#include "LoadSystemHarness.h"

namespace slxio
{
    TEST_CASE("LoadSystem loads Simulink 2021 models")
    {
        CHECK(LoadSystemHarness("R2021a", "Asynchronous_machine_model.slx"));
        CHECK(LoadSystemHarness("R2021a", "BoostConverterPIControlDemo.slx"));
        CHECK(LoadSystemHarness("R2021a", "cvtModel.slx"));
        CHECK(LoadSystemHarness("R2021a", "SPWMInverterDemo.slx"));
        CHECK(LoadSystemHarness("R2021a", "newton_cradle.slx"));
    }

}; // namespace slxio
