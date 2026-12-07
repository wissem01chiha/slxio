#include <doctest.h>
#include "LoadSystemHarness.h"

namespace slxio
{
    TEST_CASE("LoadSystem loads Simulink 2023 models")
    {
        CHECK(LoadSystemHarness("R2023a", "Asynchronous_machine_model.slx"));
        CHECK(LoadSystemHarness("R2023a", "BoostConverterPIControlDemo.slx"));
        CHECK(LoadSystemHarness("R2023a", "cvtModel.slx"));
        CHECK(LoadSystemHarness("R2023a", "SPWMInverterDemo.slx"));
        CHECK(LoadSystemHarness("R2023a", "newton_cradle.slx"));
    }

}; // namespace slxio
