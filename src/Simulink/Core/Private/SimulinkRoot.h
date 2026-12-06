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
    class SimulinkArray;
    class SimulinkObject;

    /**
     * @class SimulinkRoot
     * @brief A Mimic for SimulinkRoot Object given by sfroot function
     * @see
     * https://www.mathworks.com/help/stateflow/ref/sfroot.html?s_tid=srchtitle_support_results_10_Simulink.Root+object
     */
    //     class SLXIO_APIEXPORT SimulinkRoot final
    //     {
    //     public:
    //         /* Default Construtor */
    //         SimulinkRoot();

    //         /* Default Destructor */
    //         ~SimulinkRoot() = default;

    //         /* Deleted copy constructor */
    //         SimulinkRoot(const SimulinkRoot&) = delete;

    //         /* Deleted copy assignment operator */
    //         SimulinkRoot& operator=(const SimulinkRoot&) = delete;

    //         /* Deleted move constructor */
    //         SimulinkRoot(SimulinkRoot&& other) = delete;

    //         /* Deleted move assignment operator */
    //         SimulinkRoot& operator=(SimulinkRoot&& other) = delete;

    //         SimulinkArray* GetSubsystems();
    //         SimulinkArray* GetConfigSets();

    //         /* Find the state named A.*/
    //     private:
    //         SimulinkArray* Subsystems;
    //         SimulinkArray* ConfigSets;
    //     };

}; // namespace slxio
