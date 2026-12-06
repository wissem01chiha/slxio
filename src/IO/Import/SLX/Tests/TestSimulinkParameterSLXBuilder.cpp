#include <doctest.h>
#include "SimulinkParameterSLXBuilder.h"
#include "SLXSection.h"

namespace slxio
{
    namespace
    {
        class OtherDataObject final : public IObject
        {
        };
    } // namespace

    TEST_CASE("Parameter builder parsing test")
    {
        pugi::xml_document document;
        REQUIRE(document.load_string("<P Name=\"SavedCharacterEncoding\" Class=\"double\">"
                                     "windows-1252</P>"));

        SimulinkParameterSLXBuilder builder;
        SLXSection input(document.child("P"));
        BuildObject result = builder.Build(input);

        REQUIRE(result.m_error == ErrorCode::Ok);
        auto output = std::dynamic_pointer_cast<SimulinkParameter>(result.m_output);
        REQUIRE(output != nullptr);

        CHECK(output->GetValue() == "windows-1252");
        CHECK(output->GetSimulinkDataType() == SimulinkDataType::Double);
    }

    TEST_CASE("Parameter builder missing data type test")
    {
        pugi::xml_document document;
        REQUIRE(document.load_string("<P Name=\"LibraryLinkDisplay\">disabled</P>"));

        SimulinkParameterSLXBuilder builder;
        SLXSection input(document.child("P"));
        BuildObject result = builder.Build(input);

        REQUIRE(result.m_error == ErrorCode::InvalidDataType);
        REQUIRE(result.m_output != nullptr);
    }

    TEST_CASE("Parameter builder non-section test")
    {
        SimulinkParameterSLXBuilder builder;
        OtherDataObject input;

        BuildObject result = builder.Build(input);

        CHECK(result.m_error == ErrorCode::InvalidArgument);
        CHECK(result.m_output == nullptr);
    }

    TEST_CASE("Parameter builder unknown data type test")
    {
        pugi::xml_document document;
        REQUIRE(document.load_string("<P Name=\"Value\" Class=\"unknown\">text</P>"));

        SimulinkParameterSLXBuilder builder;
        SLXSection input(document.child("P"));

        BuildObject result;
        CHECK_NOTHROW(result = builder.Build(input));

        CHECK(result.m_error == ErrorCode::InvalidDataType);
        CHECK(result.m_output == nullptr);
    }

    TEST_CASE("Parameter builder rejects a non-parameter node")
    {
        pugi::xml_document document;
        REQUIRE(document.load_string("<Object/>"));

        SimulinkParameterSLXBuilder builder;
        SLXSection input(document.child("Object"));
        BuildObject result = builder.Build(input);

        CHECK(result.m_error == ErrorCode::InvalidArgument);
        CHECK(result.m_output == nullptr);
    }
} // namespace slxio
