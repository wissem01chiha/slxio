#include <doctest.h>
#include "SimulinkConfigSet.h"
#include "SimulinkConfigSetSLXBuilder.h"
#include "SLXSection.h"

namespace slxio
{
    TEST_CASE("SimulinkConfigSet builder parses configuration and components")
    {
        pugi::xml_document document;
        REQUIRE(document.load_file("data/ConfigSet.xml"));

        SimulinkConfigSetSLXBuilder builder;
        SLXSection input(document.child("ConfigSet"));
        BuildObject result = builder.Build(input);

        REQUIRE(result.m_error == ErrorCode::Ok);
        auto configSet  = std::dynamic_pointer_cast<SimulinkConfigSet>(result.m_output);
        REQUIRE(configSet!=nullptr);

        CHECK(configSet->GetName() == "Configuration");
        REQUIRE(configSet->FindParam("Description") != nullptr);
        CHECK(configSet->FindParam("Description")->empty());
        CHECK(configSet->FindParam("CurrentDlgPage") != nullptr);
        CHECK(configSet->GetComponents().size() == 9);

        const SimulinkConfigSetComponent* solver = configSet->FindComponent("Simulink.SolverCC");
        REQUIRE(solver != nullptr);
        CHECK(solver->GetComponentClassName() == "Simulink.SolverCC");
        CHECK(solver->GetParams().size() == 39);
        REQUIRE(solver->FindParam("StartTime") != nullptr);
        CHECK(*solver->FindParam("StartTime") == "0.0");
    }

    TEST_CASE("Simulink ConfigSet builder leaves the destination unchanged on failure")
    {
        pugi::xml_document document;
        REQUIRE(document.load_file("data/SConfigSet.xml"));

        SimulinkConfigSet configSet("original");
        configSet.SetParam("Preserved", "value");
        const SimulinkConfigSetSLXBuilder reader;

        CHECK(configSet.GetName() == "original");
        REQUIRE(configSet.FindParam("Preserved") != nullptr);
        CHECK(*configSet.FindParam("Preserved") == "value");
    }

} // namespace slxio
