#include "Common.h"
#include "SimulinkModelInfo.h"
#include <doctest.h>

namespace slxio
{

    TEST_CASE("Model Info return empty struct when input path empty test")
    {
        fs::path path;
        SimulinkModelInfo info = ModelInfo(path);
        CHECK(info.m_dataTypeOverride.empty());
    }

} // namespace slxio