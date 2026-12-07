#include <doctest.h>
#include "LoadSystemHarness.h"

namespace slxio
{
    TEST_CASE("LoadSystem loads Simulink 2020 models")
    {
        CHECK(LoadSystemHarness("R2020a", "Asynchronous_machine_model.slx"));
        CHECK(LoadSystemHarness("R2020a", "BoostConverterPIControlDemo.slx"));
        CHECK(LoadSystemHarness("R2020a", "cvtModel.slx"));
        CHECK(LoadSystemHarness("R2020a", "SPWMInverterDemo.slx"));
        CHECK(LoadSystemHarness("R2020a", "newton_cradle.slx"));
    }

}; // namespace slxio
