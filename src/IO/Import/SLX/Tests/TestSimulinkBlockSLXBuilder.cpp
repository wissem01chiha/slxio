#include <doctest.h>
#include <pugixml.h>
#include "SimulinkBlockSLXBuilder.h"
#include "SLXSection.h"

namespace slxio
{
    namespace
    {
        class OtherObj : public IObject
        {
        };
    } // namespace

    TEST_CASE("Simulink block builder invalid input type test")
    {
        SimulinkBlockSLXBuilder builder;
        OtherObj obj;
        BuildObject result = builder.Build(obj);
        CHECK(result.m_error != ErrorCode::Ok);
        CHECK(result.m_children.empty());
        CHECK(result.m_output == nullptr);
    }

    TEST_CASE("Simulink block builder global parse valid input test")
    {
        pugi::xml_document document;
        REQUIRE(document.load_file("data/Block.xml"));

        SimulinkBlockSLXBuilder builder;
        SLXSection input(document.child("Block"));
        BuildObject result = builder.Build(input);
        CHECK(result.m_error == ErrorCode::Ok);
        CHECK(result.m_output != nullptr);
        CHECK(!result.m_children.empty());
    }

    // TEST_CASE_FIXTURE(SimulinkBlockParserTestFixture, "BlockParserTest")
    // {
    //     xmlNodePtr nodePtr = getXmlNodePtr("block.xml");
    //     HError status = parserPtr->setInputData(nodePtr);
    //     CHECK(status == E_OK);

    //     status = parserPtr->parse();
    //     CHECK(status == E_OK);

    //     std::shared_ptr<SimulinkBlock> blockObj = parserPtr->getOutputData();
    //     CHECK(blockObj->GetId() == 6);
    //     CHECK(blockObj->getName() == "Driving Cycle");
    //     std::cout << blockObj->ToString() << std::endl;

    //     auto blockType = blockObj->getBlockType();
    //     CHECK(blockType.ToString() == "FromWorkspace");
    //     CHECK(blockType.isA(SimulinkBlockType::Type::FromWorkspace));
    // }

    // TEST_CASE_FIXTURE(SimulinkBlockParserTestFixture, "BlockParamtersValidationTest")
    // {
    //     xmlNodePtr nodePtr = getXmlNodePtr("block.xml");
    //     parserPtr->setInputData(nodePtr);
    //     parserPtr->parse();

    //     std::shared_ptr<SimulinkBlock> blockObj = parserPtr->getOutputData();
    //     std::shared_ptr<SimulinkParameter> parameter = blockObj->getParameter("Tag");
    //     CHECK(parameter != nullptr);
    //     CHECK(strcmp(parameter->getValue(), "cycle") == 0);

    //     parameter = blockObj->getParameter("Ports");
    //     CHECK(parameter != nullptr);
    //     CHECK(strcmp(parameter->getValue(), "[0, 5]") == 0);

    //     parameter = blockObj->getParameter("Position");
    //     CHECK(parameter != nullptr);
    //     CHECK(strcmp(parameter->getValue(), "[365, 262, 455, 408]") == 0);
    // }

}; // namespace slxio
