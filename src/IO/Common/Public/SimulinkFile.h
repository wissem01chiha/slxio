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
#include "XMLDocumentObject.h"
#include "Config.h"
#include "Error.h"
#if SIMULINK_2024
#include "yyjson.h"
#endif

namespace slxio
{
    struct SimulinkFileInfo;

    /**
     * A Simulink model file, combining metadata and XML
     * sections.
     */
    struct SimulinkFile
    {
        XMLDocumentObject m_blockdiagram;
        XMLDocumentObject m_modelDictionary;
        XMLDocumentObject m_configSetInfo;
        XMLDocumentObject m_bddefaults;
        XMLDocumentObject m_scheduleEditor;
        XMLDocumentObject m_scheduleCore;
#if SIMULINK_2024
        yyjson_doc* m_graphicalInterface = nullptr;
#else
        XMLDocumentObject m_graphicalInterface;
#endif
        XMLDocumentObject m_coreProperties;
        XMLDocumentObject m_mwcoreProperties;
        XMLDocumentObject m_mwcorePropertiesExtension;
        std::vector<XMLDocumentObject> m_configSets;
    };

    SimulinkFileInfo GetInfo(const SimulinkFile& file);
    void SetInfo(SimulinkFile& file, const SimulinkFileInfo& info);

}; // namespace slxio
