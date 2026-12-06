#include "Common.h"
#include <doctest.h>

namespace slxio
{

    namespace
    {
        // get the full path to the test data directory data/
        fs::path TestDataDir()
        {
            return fs::path(__FILE__).parent_path().parent_path() / "Tests/data";
        }

    } // namespace

    TEST_CASE("Load system return nullptr when input path empty test")
    {
        fs::path path;
        SimulinkModel* model = LoadSystem(path);
        CHECK(model == nullptr);
    }

    TEST_CASE("Load system return nullptr when input path not exist test")
    {
        fs::path path = "not_exist.slx";
        SimulinkModel* model = LoadSystem(path);
        CHECK(model == nullptr);
    }

    TEST_CASE("Load system return a valid model test")
    {
        fs::path path = TestDataDir() / "TestAsset6.slx";
        SimulinkModel* model = LoadSystem(path);
        CHECK(model != nullptr);
    }

} // namespace slxio