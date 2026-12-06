#include <doctest.h>
#include "SimulinkParameter.h"
#include "SimulinkParameterInfo.h"

namespace slxio
{

    TEST_CASE("Simulink parameter default construction")
    {
        SimulinkParameter param;

        CHECK(param.GetSimulinkDataType() == SimulinkDataType::Auto);
    }

    TEST_CASE("Simulink parameter construction with value")
    {
        SimulinkParameter param("123");

        CHECK(param.GetValue() == "123");
    }

    TEST_CASE("Simulink parameter integer conversion")
    {
        SimulinkParameter param("123");

        CHECK(param.GetValueAsInt() == 123);
    }

    TEST_CASE("Simulink parameter float conversion")
    {
        SimulinkParameter param("3.14");

        CHECK(param.GetValueAsFloat() == doctest::Approx(3.14f));
    }

    TEST_CASE("Simulink parameter double conversion")
    {
        SimulinkParameter param("3.14159265");

        CHECK(param.GetValueAsDouble() == doctest::Approx(3.14159265));
    }

    TEST_CASE("Simulink parameter data type setter/getter")
    {
        SimulinkParameter param;

        param.SetSimulinkDataType(SimulinkDataType::Double);

        CHECK(param.GetSimulinkDataType() == SimulinkDataType::Double);
    }

    TEST_CASE("Simulink parameter copy constructor test")
    {
        SimulinkParameter param("123");
        param.SetSimulinkDataType(SimulinkDataType::Double);
        param.GetSimulinkParameterInfo().SetDescription("source");

        SimulinkParameter copy(param);
        copy.GetSimulinkParameterInfo().SetDescription("copy");

        CHECK(copy.GetValue() == "123");
        CHECK(copy.GetSimulinkDataType() == SimulinkDataType::Double);
        CHECK(copy.GetSimulinkParameterInfo().GetDescription() == "copy");
        CHECK(param.GetSimulinkParameterInfo().GetDescription() == "source");
    }

}; // namespace slxio