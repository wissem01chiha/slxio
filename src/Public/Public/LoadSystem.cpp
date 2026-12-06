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

#include "Common.h"
#include "SimulinkModel.h"
#include "SimulinkModelSLXBuilder.h"
#if SLXIO_MDL
#include "SimulinkModelMDLBuilder.h"
#endif
#include "Archive.h"
#include "Tempdir.h"

namespace slxio
{

    SimulinkModel* LoadSystem(const fs::path& path)
    {
        if (path.empty())
        {
            return nullptr;
        }
        SimulinkModelSLXBuilder mdlbuilder;

        return new SimulinkModel();
    }

}; // namespace slxio
