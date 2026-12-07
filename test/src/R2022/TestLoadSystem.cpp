#include <doctest.h>
#include "LoadSystemHarness.h"

namespace slxio
{
    TEST_CASE("LoadSystem loads Simulink 2022 models")
    {
        CHECK(LoadSystemHarness("R2022a", "Asynchronous_machine_model.slx"));
        CHECK(LoadSystemHarness("R2022a", "BoostConverterPIControlDemo.slx"));
        CHECK(LoadSystemHarness("R2022a", "cvtModel.slx"));
        CHECK(LoadSystemHarness("R2022a", "SPWMInverterDemo.slx"));
        CHECK(LoadSystemHarness("R2022a", "newton_cradle.slx"));
    }

}; // namespace slxio
