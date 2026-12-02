#include <doctest.h>
#include "SimulinkConfigSetComponentBuilder.h"
#include "SLXSection.h"

namespace slxio
{
    TEST_CASE("Configset component builder class name and parameters test")
    {
        pugi::xml_document document;
        REQUIRE(document.load_string("<Object ObjectID=\"6\" ClassName=\"Simulink.HardwareCC\">"
                                     "<P Name=\"DisabledProps\">[]</P>"
                                     "<P Name=\"Description\"/>"
                                     "<P Name=\"ProdBitPerChar\">8</P>"
                                     "</Object>"));

        SimulinkConfigSetComponentBuilder builder;
        SLXSection input(document.child("Object"));
        BuildResult result = builder.Build(input);

        REQUIRE(result.m_error == ErrorCode::Ok);
        auto output =
            std::dynamic_pointer_cast<SimulinkConfigSetComponent>(result.m_output);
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

        SimulinkConfigSetComponentBuilder builder;
        SLXSection input(document.child("Array"));
        BuildResult result = builder.Build(input);

        CHECK(result.m_error == ErrorCode::InvalidArgument);
        CHECK(result.m_output == nullptr);
    }
} // namespace slxio
