#include <doctest.h>
#include "SimulinkArrayBuilder.h"
#include "SimulinkObject.h"
#include "SLXSection.h"
#include "SimulinkParameter.h"
#include "SimulinkDataType.h"

namespace slxio
{
    namespace
    {
        class OtherDataObject final : public IObject
        {
        };
    } // namespace

    TEST_CASE("Array builder parses metadata and nested elements")
    {
        pugi::xml_document document;
        REQUIRE(
            document.load_string("<Array PropName=\"items\" Type=\"Cell\" Dimension=\"1*1\">"
                                 "<Object ObjectID=\"6\" PropName=\"item\" ClassName=\"Example\">"
                                 "<P Name=\"Visible\" Class=\"logical\">0</P>"
                                 "<Array PropName=\"children\" Type=\"Cell\" Dimension=\"1*1\">"
                                 "<Object ObjectID=\"7\"/>"
                                 "</Array>"
                                 "</Object>"
                                 "</Array>"));

        SimulinkArrayBuilder builder;
        SLXSection input(document.child("Array"));
        BuildResult result = builder.Build(input);

        REQUIRE(result.m_error == ErrorCode::Ok);
        auto output = std::dynamic_pointer_cast<SimulinkArray>(result.m_output);
        REQUIRE(output != nullptr);

        CHECK(output->GetName() == "items");
        CHECK(output->GetDimension() == "1*1");
        REQUIRE(output->GetChildren().size() == 1);

        auto object =
            std::dynamic_pointer_cast<SimulinkObject>(output->GetChildren().front());
        REQUIRE(object != nullptr);
        CHECK(object->GetIndex() == "6");
        CHECK(object->GetName() == "item");
        CHECK(object->ToString().find("Class: Example") != std::string::npos);

        const auto visible = object->GetParameter("0");
        REQUIRE(visible != nullptr);
        CHECK(visible->GetValue() == "0");
        CHECK(visible->GetSimulinkDataType() == SimulinkDataType::Boolean);

        REQUIRE(object->GetChildren().size() == 1);
        const auto nestedArray =
            std::dynamic_pointer_cast<SimulinkArray>(object->GetChildren().front());
        REQUIRE(nestedArray != nullptr);
        REQUIRE(nestedArray->GetChildren().size() == 1);
        const auto nestedObject =
            std::dynamic_pointer_cast<SimulinkObject>(nestedArray->GetChildren().front());
        REQUIRE(nestedObject != nullptr);
        CHECK(nestedObject->GetIndex() == "7");
    }

    TEST_CASE("Array builder parses arrays without nested elements")
    {
        pugi::xml_document document;
        REQUIRE(document.load_string(
            "<Array PropName=\"text\" Type=\"Cell\" Dimension=\"1*1\"><Cell>[]</Cell></Array>"));

        SimulinkArrayBuilder builder;
        SLXSection input(document.child("Array"));
        BuildResult result = builder.Build(input);

        REQUIRE(result.m_error == ErrorCode::Ok);
        auto output = std::dynamic_pointer_cast<SimulinkArray>(result.m_output);
        REQUIRE(output != nullptr);
    
        CHECK(output->GetChildren().empty());
    }

    TEST_CASE("Array builder rejects non-section input")
    {
        SimulinkArrayBuilder builder;
        OtherDataObject input;

        BuildResult result = builder.Build(input);

        CHECK(result.m_error == ErrorCode::InvalidArgument);
        CHECK(result.m_output == nullptr);
    }

    TEST_CASE("Array builder rejects a non-array node")
    {
        pugi::xml_document document;
        REQUIRE(document.load_string("<Object/>"));

        SimulinkArrayBuilder builder;
        SLXSection input(document.child("Object"));
        BuildResult result = builder.Build(input);

        CHECK(result.m_error == ErrorCode::InvalidArgument);
        CHECK(result.m_output == nullptr);
    }

    TEST_CASE("Array builder rejects malformed nested object identifiers")
    {
        pugi::xml_document document;
        REQUIRE(document.load_string("<Array><Object ObjectID=\"not-a-number\"/></Array>"));

        SimulinkArrayBuilder builder;
        SLXSection input(document.child("Array"));
        BuildResult result = builder.Build(input);

        CHECK(result.m_error == ErrorCode::InvalidArgument);
        CHECK(result.m_output == nullptr);
    }
} // namespace slxio
