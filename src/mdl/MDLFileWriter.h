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

#pragma once

#include "CommonPCH.h"
#include "SimulinkFileInfo.h"
#include "Error.h"
#include "Compiler.h"

namespace slxio
{
    struct MDLFile;

    class MDLFileWriter
    {
    public:
        static MDLFile Save(const fs::path& path, ErrorCode& ec);
        static SimulinkFileInfo GetSimulinkFileInfo(const fs::path& path, ErrorCode& ec);

    private:
        NODISCARD static ErrorCode SaveGraphicalInterface(MDLFile& file, const fs::path& directory);
        NODISCARD static ErrorCode SaveCoreProperties(MDLFile& file, const fs::path& directory);
        NODISCARD static ErrorCode SaveMwCoreProperties(MDLFile& file, const fs::path& directory);
        NODISCARD static ErrorCode SaveMwCorePropertiesExtension(MDLFile& file,
                                                                 const fs::path& directory);
        NODISCARD static ErrorCode SaveConfigSetInfo(MDLFile& file, const fs::path& directory);
        NODISCARD static ErrorCode SaveBlockDiagram(MDLFile& file, const fs::path& directory);
        NODISCARD static ErrorCode SaveModelDictionary(MDLFile& file, const fs::path& directory);
        NODISCARD static ErrorCode SaveBdDefaults(MDLFile& file, const fs::path& directory);
        NODISCARD static ErrorCode SaveScheduleEditor(MDLFile& file, const fs::path& directory);
        NODISCARD static ErrorCode SaveScheduleCore(MDLFile& file, const fs::path& directory);
    };

}; // namespace slxio