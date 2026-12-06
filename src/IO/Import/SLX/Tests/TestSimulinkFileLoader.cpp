#include <doctest.h>
#include "SimulinkFile.h"
#include "SimulinkFileInfo.h"
#include "SimulinkFileLoader.h"
#include "Config.h"

namespace slxio
{

#if SIMULINK_2019
    TEST_CASE("Load a simulink file from directory basic test")
    {
        ErrorCode ec = ErrorCode::Ok;
        const SimulinkFile file = SimulinkFileLoader::Load("data/2019b/CAP", ec);
        CHECK(ec == ErrorCode::Ok);
        INFO(make_error_code(ec).message());
        REQUIRE_FALSE(file.m_coreProperties.Empty());
        REQUIRE_FALSE(file.m_mwcoreProperties.Empty());
        REQUIRE_FALSE(file.m_graphicalInterface.Empty());

        REQUIRE_FALSE(file.m_mwcorePropertiesExtension.Empty());
        REQUIRE_FALSE(file.m_configSetInfo.Empty());
        REQUIRE_FALSE(file.m_blockdiagram.Empty());
        REQUIRE_FALSE(file.m_modelDictionary.Empty());
        REQUIRE_FALSE(file.m_bddefaults.Empty());
        REQUIRE_FALSE(file.m_scheduleEditor.Empty());
        REQUIRE_FALSE(file.m_scheduleCore.Empty());
        REQUIRE_FALSE(file.m_mwcorePropertiesExtension.Empty());

        const SimulinkFileInfo info = GetInfo(file);
        CHECK_EQ(info.m_creator, "chiha");
        CHECK_EQ(info.m_category, "model");
        CHECK_EQ(info.m_version, "R2019b");
        CHECK_EQ(info.m_revision, "1.72");
        CHECK_EQ(info.m_modified, "2026-11-20T10:13:18Z");
        CHECK_EQ(info.m_contentTypeFriendlyName, "Simulink Model");
        CHECK_EQ(info.m_matlabRelease, "R2019b");
        CHECK_EQ(info.m_contentType, "application/vnd.mathworks.simulink.model");
    }

    TEST_CASE("Get Simulink file info from extracted directory")
    {
        ErrorCode ec = ErrorCode::Ok;
        const SimulinkFileInfo info = SimulinkFileLoader::GetSimulinkFileInfo("data/2019b/CAP", ec);
        CHECK_EQ(info.m_version, "R2019b");
        CHECK_EQ(info.m_revision, "1.72");
        CHECK_EQ(info.m_matlabRelease, "R2019b");
        CHECK_EQ(info.m_modified, "2026-11-20T10:13:18Z");
        CHECK_EQ(info.m_creator, "chiha");
        CHECK_EQ(info.m_category, "model");
        CHECK_EQ(info.m_contentTypeFriendlyName, "Simulink Model");
        CHECK_EQ(info.m_contentType, "application/vnd.mathworks.simulink.model");
    }
#endif

#if SIMULINK_2024
    TEST_CASE("Load a simulink file from directory basic test")
    {
        ErrorCode ec24 = ErrorCode::Ok;
        const SimulinkFile file_24 = SimulinkFileLoader::Load("data/2024b/CAP", ec24);
        CHECK(ec24 == ErrorCode::Ok);
        INFO(make_error_code(ec24).message());
        CHECK(file_24.m_graphicalInterface != nullptr);
    }

    TEST_CASE("Get Simulink file info from extracted directory")
    {
        ErrorCode ec = ErrorCode::Ok;
        const SimulinkFileInfo info = SimulinkFileLoader::GetSimulinkFileInfo("data/2024b/CAP", ec);
        CHECK_EQ(info.m_version, "R2024b");
        CHECK_EQ(info.m_revision, "11.0");
        CHECK_EQ(info.m_matlabRelease, "R2024b");
        CHECK_EQ(info.m_modified, "2026-11-20T10:33:14Z");
        CHECK_EQ(info.m_creator, "chiha");
        CHECK_EQ(info.m_category, "model");
        CHECK_EQ(info.m_contentTypeFriendlyName, "Simulink Model");
        CHECK_EQ(info.m_contentType, "application/vnd.mathworks.simulink.model");
        CHECK(ec == ErrorCode::Ok);
    }
#endif

} // namespace slxio
