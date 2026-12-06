/*
 * Copyright 2025-2026 Wissem Chiha
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "SimulinkFileLoader.h"
#include "SimulinkFile.h"
#include "Config.h"

#define RETURN_IF_FAILED(expr)                                                                     \
    if ((ec = (expr)) != ErrorCode::Ok)                                                            \
    return file

namespace slxio
{

#if SIMULINK_2024

    NODISCARD ErrorCode SimulinkFileLoader::LoadGraphicalInterface(SimulinkFile& file,
                                                                   const fs::path& directory)
    {
        const std::string path = (directory / "simulink/graphicalInterface.json").string();
        if (!fs::exists(path))
        {
            return ErrorCode::LoadGraphicalInterfaceFail;
        }
        yyjson_read_err err{};
        yyjson_read_flag flg = YYJSON_READ_ALLOW_COMMENTS | YYJSON_READ_ALLOW_TRAILING_COMMAS;
        file.m_graphicalInterface = yyjson_read_file(path.c_str(), flg, nullptr, &err);
        if (!file.m_graphicalInterface)
        {
            return ErrorCode::LoadGraphicalInterfaceFail;
        }
        return ErrorCode::Ok;
    }
#else
    NODISCARD ErrorCode SimulinkFileLoader::LoadGraphicalInterface(SimulinkFile& file,
                                                                   const fs::path& directory)
    {
        const std::string path = (directory / "simulink/graphicalInterface.xml").string();
        if (!fs::exists(path))
        {
            return ErrorCode::LoadGraphicalInterfaceFail;
        }
        auto result = file.m_graphicalInterface.GetDocument().load_file(path.c_str());
        if (!result)
        {
            return ErrorCode::LoadGraphicalInterfaceFail;
        }
        return ErrorCode::Ok;
    }
#endif

    NODISCARD ErrorCode SimulinkFileLoader::LoadCoreProperties(SimulinkFile& file,
                                                               const fs::path& directory)
    {
        const auto path = directory / "metadata/coreProperties.xml";

        if (!fs::exists(path))
        {
            return ErrorCode::LoadCorePropertiesFail;
        }

        return file.m_coreProperties.GetDocument().load_file(path.string().c_str())
                   ? ErrorCode::Ok
                   : ErrorCode::LoadCorePropertiesFail;
    }

    NODISCARD ErrorCode SimulinkFileLoader::LoadMwCoreProperties(SimulinkFile& file,
                                                                 const fs::path& directory)
    {
        const auto path = directory / "metadata/mwcoreProperties.xml";

        if (!fs::exists(path))
        {
            return ErrorCode::LoadMwCorePropertiesFail;
        }

        return file.m_mwcoreProperties.GetDocument().load_file(path.string().c_str())
                   ? ErrorCode::Ok
                   : ErrorCode::LoadMwCorePropertiesFail;
    }

    NODISCARD ErrorCode SimulinkFileLoader::LoadMwCorePropertiesExtension(SimulinkFile& file,
                                                                          const fs::path& directory)
    {
        const auto path = directory / "metadata/mwcorePropertiesExtension.xml";

        if (!fs::exists(path))
        {
            return ErrorCode::LoadMwCorePropertiesExtensionFail;
        }

        return file.m_mwcorePropertiesExtension.GetDocument().load_file(path.string().c_str())
                   ? ErrorCode::Ok
                   : ErrorCode::LoadMwCorePropertiesExtensionFail;
    }

    NODISCARD ErrorCode SimulinkFileLoader::LoadConfigSetInfo(SimulinkFile& file,
                                                              const fs::path& directory)
    {
        const auto path = directory / "simulink/configSetInfo.xml";

        if (!fs::exists(path))
        {
            return ErrorCode::LoadConfigSetInfoFail;
        }

        return file.m_configSetInfo.GetDocument().load_file(path.string().c_str())
                   ? ErrorCode::Ok
                   : ErrorCode::LoadConfigSetInfoFail;
    }

    NODISCARD ErrorCode SimulinkFileLoader::LoadBlockDiagram(SimulinkFile& file,
                                                             const fs::path& directory)
    {
        const auto path = directory / "simulink/blockdiagram.xml";

        if (!fs::exists(path))
        {
            return ErrorCode::LoadBlockDiagramFail;
        }

        return file.m_blockdiagram.GetDocument().load_file(path.string().c_str())
                   ? ErrorCode::Ok
                   : ErrorCode::LoadBlockDiagramFail;
    }

    NODISCARD ErrorCode SimulinkFileLoader::LoadModelDictionary(SimulinkFile& file,
                                                                const fs::path& directory)
    {
        const auto path = directory / "simulink/modelDictionary.xml";

        if (!fs::exists(path))
        {
            return ErrorCode::LoadModelDictionaryFail;
        }

        return file.m_modelDictionary.GetDocument().load_file(path.string().c_str())
                   ? ErrorCode::Ok
                   : ErrorCode::LoadModelDictionaryFail;
    }

    NODISCARD ErrorCode SimulinkFileLoader::LoadBdDefaults(SimulinkFile& file,
                                                           const fs::path& directory)
    {
        const auto path = directory / "simulink/bddefaults.xml";

        if (!fs::exists(path))
        {
            return ErrorCode::LoadBdDefaultsFail;
        }

        return file.m_bddefaults.GetDocument().load_file(path.string().c_str())
                   ? ErrorCode::Ok
                   : ErrorCode::LoadBdDefaultsFail;
    }

    NODISCARD ErrorCode SimulinkFileLoader::LoadScheduleEditor(SimulinkFile& file,
                                                               const fs::path& directory)
    {
        const auto path = directory / "simulink/ScheduleEditor.xml";

        if (!fs::exists(path))
        {
            return ErrorCode::LoadScheduleEditorFail;
        }

        return file.m_scheduleEditor.GetDocument().load_file(path.string().c_str())
                   ? ErrorCode::Ok
                   : ErrorCode::LoadScheduleEditorFail;
    }

    NODISCARD ErrorCode SimulinkFileLoader::LoadScheduleCore(SimulinkFile& file,
                                                             const fs::path& directory)
    {
        const auto path = directory / "simulink/ScheduleCore.xml";

        if (!fs::exists(path))
        {
            return ErrorCode::LoadScheduleCoreFail;
        }

        return file.m_scheduleCore.GetDocument().load_file(path.string().c_str())
                   ? ErrorCode::Ok
                   : ErrorCode::LoadScheduleCoreFail;
    }

    NODISCARD SimulinkFile SimulinkFileLoader::Load(const fs::path& directory, ErrorCode& ec)
    {
        SimulinkFile file;

        RETURN_IF_FAILED(LoadCoreProperties(file, directory));
        RETURN_IF_FAILED(LoadGraphicalInterface(file, directory));
        RETURN_IF_FAILED(LoadMwCoreProperties(file, directory));
        RETURN_IF_FAILED(LoadMwCorePropertiesExtension(file, directory));
        RETURN_IF_FAILED(LoadConfigSetInfo(file, directory));
        RETURN_IF_FAILED(LoadBlockDiagram(file, directory));
        RETURN_IF_FAILED(LoadModelDictionary(file, directory));
        RETURN_IF_FAILED(LoadBdDefaults(file, directory));
        RETURN_IF_FAILED(LoadScheduleEditor(file, directory));
        RETURN_IF_FAILED(LoadScheduleCore(file, directory));

        ec = ErrorCode::Ok;
        return file;
    }

    SimulinkFileInfo SimulinkFileLoader::GetSimulinkFileInfo(const fs::path& path, ErrorCode& ec)
    {
        SimulinkFile file = SimulinkFileLoader::Load(path, ec);
        return GetInfo(file);
    }

}; // namespace slxio