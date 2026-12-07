#include <doctest.h>
#include "LoadSystemHarness.h"

namespace slxio
{
    TEST_CASE("LoadSystem loads Simulink 2025 models")
    {
        CHECK(LoadSystemHarness("R2025a", "Asynchronous_machine_model.slx"));
        CHECK(LoadSystemHarness("R2025a", "BoostConverterPIControlDemo.slx"));
        CHECK(LoadSystemHarness("R2025a", "cvtModel.slx"));
        CHECK(LoadSystemHarness("R2025a", "SPWMInverterDemo.slx"));
        CHECK(LoadSystemHarness("R2025a", "newton_cradle.slx"));
    }

}; // namespace slxio
