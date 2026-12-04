#include <doctest.h>
#include "SimulinkBlock.h"

namespace slxio
{
    TEST_CASE("Simulink block default constructor test")
    {
        SimulinkBlock* block = new SimulinkBlock();
        CHECK(block != nullptr);
        CHECK(block->GetType() == SimulinkBlockType::NotSupported);
        delete block;
    }

    TEST_CASE("Simulink block copy constructor test")
    {
        SimulinkBlock* pblockPtr = new SimulinkBlock();
        SimulinkBlock* block = new SimulinkBlock(*pblockPtr);
        CHECK(block != nullptr);
        delete block;
        delete pblockPtr;
    }

    TEST_CASE("Add subblock to block test")
    {
        SimulinkBlock* parentblockPtr = new SimulinkBlock(SimulinkBlockType::Accumulator);
        SimulinkBlock childblockPtr = SimulinkBlock(SimulinkBlockType::Acos);

        ErrorCode status = parentblockPtr->AddSubBlock(childblockPtr);
        CHECK(status == ErrorCode::Ok);
        CHECK(parentblockPtr->HasSubBlocks());
        delete parentblockPtr;
    }

    TEST_CASE("Simulink block ToString serializes type and sub blocks")
    {
        SimulinkBlock block(SimulinkBlockType::Accumulator);
        SimulinkBlock child(SimulinkBlockType::Acos);
        REQUIRE(block.AddSubBlock(child) == ErrorCode::Ok);

        const std::string text = block.ToString();
        CHECK(text.find("Type=Accumulator") != std::string::npos);
        CHECK(text.find("SubBlocks=[SimulinkBlock[") != std::string::npos);
        CHECK(text.find("Type=Acos") != std::string::npos);
    }

    TEST_CASE("Simulink block GetSubBlocks returns added sub blocks")
    {
        SimulinkBlock block(SimulinkBlockType::Accumulator);
        CHECK(block.GetSubBlocks().empty());

        SimulinkBlock child(SimulinkBlockType::Acos);
        REQUIRE(block.AddSubBlock(child) == ErrorCode::Ok);

        const std::set<SimulinkBlock> subBlocks = block.GetSubBlocks();
        REQUIRE(subBlocks.size() == 1);
        CHECK(subBlocks.begin()->GetType() == SimulinkBlockType::Acos);
    }

    // TEST_CASE("RemoveSubBlockTest")
    // {
    //     SimulinkBlock* parentblockPtr = new SimulinkBlock(SimulinkBlockType::Constant);

    //     std::shared_ptr<SimulinkBlock> childblockPtr =
    //         std::make_shared<SimulinkBlock>(SimulinkBlockType::Clock, "ClockBlock", 20);

    //     HError addStatus = parentblockPtr->AddElement(childblockPtr);
    //     CHECK(addStatus == E_OK);

    //     HError RemoveStatus = parentblockPtr->RemoveElement(childblockPtr);
    //     CHECK(RemoveStatus == E_OK);
    // }

}; // namespace slxio
