#include <doctest.h>
#include "SimulinkModel.h"
#include "SimulinkParameter.h"
#include "SimulinkConfigSet.h"

namespace slxio
{

    TEST_CASE("Simulink  model default constructor test")
    {
        auto mdl = std::make_shared<SimulinkModel>();
        CHECK(mdl->GetOriginId().empty() == true);
        CHECK(mdl != nullptr);
        CHECK(mdl->GetModel() == nullptr);
        CHECK(mdl->GetModelType() == SimulinkModelType::Model);
        CHECK(mdl->GetChildren().empty() == true);
        CHECK(mdl->GetBlockDefaultParameterNames().empty() == true);
        CHECK(mdl->GetBlockDefaultParameterNames(SimulinkBlockType::Abs).empty() == true);
        CHECK(mdl->GetAnnotationDefaultParameterNames().empty() == true);
        CHECK(mdl->GetStateflowMachine() == nullptr);
    }

    TEST_CASE("Add a config set to a model test")
    {
        auto mdl = std::make_shared<SimulinkModel>();
        auto config = std::make_shared<SimulinkConfigSet>();
        CHECK(mdl->AddConfigSet("ConfigurationPROD", config) == ErrorCode::Ok);
        std::shared_ptr<SimulinkConfigSet> newConfig = mdl->GetConfigSet("ConfigurationPROD");
        CHECK(newConfig != nullptr);
        CHECK(newConfig->GetName() == config->GetName());
    }

    TEST_CASE("Simulink  model set/get config test")
    {
        auto mdl = std::make_shared<SimulinkModel>();
        auto solver = std::make_shared<SimulinkParameter>();
        solver->SetSimulinkDataType(SimulinkDataType::String);

        std::shared_ptr<SimulinkConfigSet> config = std::make_shared<SimulinkConfigSet>();
        config->SetParam("Solver", "ode");
        CHECK(mdl->AddConfigSet("ConfigurationPROD", config) == ErrorCode::Ok);

        auto ec = mdl->SetConfigSetParameter("ConfigurationPROD", "Solver", solver);
        auto ecc = make_error_code(ec);
        INFO(ecc.message());
        CHECK(ec == ErrorCode::Ok);

        auto ssolver = mdl->GetConfigSetParameter("ConfigurationPROD", "Solver");
        CHECK(ssolver != nullptr);
        CHECK(ssolver->GetSimulinkDataType() == SimulinkDataType::String);
    }
    TEST_CASE("Simulink model string serialisation not empty test")
    {
        auto mdl = std::make_shared<SimulinkModel>(SimulinkModelType::Library, "MyModel");
        INFO(mdl->ToString());
        CHECK(mdl->ToString().empty() == false);
    }

    // The block do not exist in the model so trying to set a paramete to an empty-block model
    // will do anything
    TEST_CASE("Simulink model set/get block default null parameter test")
    {
        auto mdl = std::make_shared<SimulinkModel>(SimulinkModelType::Library, "MyModel");
        SimulinkParameter parameter("slxCompressionType");
        CHECK_NOTHROW(mdl->SetBlockDefaultParameter("CompressionType", parameter));
        CHECK(mdl->GetBlockDefaultParameter("CompressionType") == nullptr);
    }

}; // namespace slxio
