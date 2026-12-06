#include <doctest.h>
#include "SimulinkConfigSetComponentSLXBuilder.h"
#include "SLXSection.h"

namespace slxio
{
    TEST_CASE("Configset component builder class name and parameters test")
    {
        pugi::xml_document document;
        REQUIRE(document.load_file("data/ConfigsetComponent.xml"));

        SimulinkConfigSetComponentSLXBuilder builder;
        SLXSection input(document.child("Object"));
        BuildObject result = builder.Build(input);

        REQUIRE(result.m_error == ErrorCode::InvalidDataType);
        auto output = std::dynamic_pointer_cast<SimulinkConfigSetComponent>(result.m_output);
        REQUIRE(output != nullptr);

        CHECK(output->GetComponentClassName() == "Simulink.HardwareCC");
        CHECK(output->GetParams().size() == 3);
        REQUIRE(output->FindParam("[]") != nullptr);
        REQUIRE(output->FindParam("Description") == nullptr);
        REQUIRE(output->FindParam("8") != nullptr);
        CHECK(output->FindParam("ProdBitPerChar") == nullptr);
    }

    TEST_CASE("Configset component builder non-object input test")
    {
        pugi::xml_document document;
        REQUIRE(document.load_string("<Array/>"));

        SimulinkConfigSetComponentSLXBuilder builder;
        SLXSection input(document.child("Array"));
        BuildObject result = builder.Build(input);

        CHECK(result.m_error == ErrorCode::InvalidArgument);
        CHECK(result.m_output == nullptr);
    }
} // namespace slxio
