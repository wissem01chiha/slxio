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

namespace slxio
{
    class SimulinkInPort;
    class SimulinkOutPort;
    class SimulinkBlock;

    using SimulinkBlockPtr = std::shared_ptr<SimulinkBlock>;
    using SimulinkInPortPtr = std::shared_ptr<SimulinkInPort>;
    using SimulinkOutPortPtr = std::shared_ptr<SimulinkOutPort>;

    /**
     * @brief A SimulinkSubsystem Object
     * @note this struct do not map to a concrete Simulink object in
     * MATLAB API rather then an extension for hiracical blcoks or models
     * manipulatoation added as a feature in the librray
     */
    class SimulinkSubsystem
    {
    public:
        SimulinkSubsystem();
        ~SimulinkSubsystem() = default;
        std::vector<SimulinkBlockPtr> GetSubsystemBlocks() const;
        std::vector<SimulinkInPortPtr> GetSubsystemInPorts() const;
        std::vector<SimulinkOutPortPtr> GetSubsystemOutPorts() const;

    private:
        std::vector<SimulinkBlockPtr> m_subsystemBlocks;
        std::vector<SimulinkInPortPtr> m_subsystemInPorts;
        std::vector<SimulinkOutPortPtr> m_subsystemOutPorts;
    };

}; // namespace slxio
