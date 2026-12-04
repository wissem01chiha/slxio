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
#include "SimulinkSubsystem.h"
#include "SimulinkBlock.h"
#include "SimulinkInPort.h"
#include "SimulinkOutPort.h"

namespace slxio
{

    SimulinkSubsystem::SimulinkSubsystem() {};

    std::vector<SimulinkBlockPtr> SimulinkSubsystem::GetSubsystemBlocks() const
    {
        return m_subsystemBlocks;
    }

    //     std::vector<std::shared_ptr<SimulinkBlock>> SimulinkSubsystem::getPorts()
    //     {
    //         return subsystemPorts;
    //     }

}; // namespace slxio
