#include <doctest.h>
#include "LoadSystemHarness.h"

namespace slxio
{
    TEST_CASE("LoadSystem loads Simulink 2024 models")
    {
        CHECK(LoadSystemHarness("R2024a", "Asynchronous_machine_model.slx"));
        CHECK(LoadSystemHarness("R2024a", "BoostConverterPIControlDemo.slx"));
        CHECK(LoadSystemHarness("R2024a", "cvtModel.slx"));
        CHECK(LoadSystemHarness("R2024a", "SPWMInverterDemo.slx"));
        CHECK(LoadSystemHarness("R2024a", "newton_cradle.slx"));
    }

}; // namespace slxio
