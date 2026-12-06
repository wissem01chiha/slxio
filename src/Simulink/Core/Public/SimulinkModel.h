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
#include "Error.h"
#include "SimulinkModelType.h"
#include "SimulinkModelInfo.h"
#include "SimulinkBlock.h"
#include "Compiler.h"
#include "SimulinkBlockType.h"

namespace slxio
{
    class SimulinkParameter;
    class SimulinkConfigSet;
    class StateflowMachine;

    using SimulinkParameterPtr = std::shared_ptr<SimulinkParameter>;
    using SimulinkBlockPtr = std::shared_ptr<SimulinkBlock>;
    using SimulinkConfigSetPtr = std::shared_ptr<SimulinkConfigSet>;
    using StateflowMachinePtr = std::shared_ptr<StateflowMachine>;

    class SimulinkModel final : public SimulinkBlock
    {
    public:
        SimulinkModel();
        SimulinkModel(const SimulinkModel&) = default;
        SimulinkModel(SimulinkModelType type, const std::string& name);
        SimulinkModel(SimulinkModelType type, std::string&& name);

        // Retrun nullptr
        std::shared_ptr<SimulinkModel> GetModel() const override;
        std::vector<std::shared_ptr<ISimulinkElement>> GetChildren() const override;

        //  Set a default parameter for all model blocks.
        void SetBlockDefaultParameter(const std::string& name, SimulinkParameter& value);

        // Set & default parameter for all blocks of a specified type.
        void SetBlockTypeDefaultParameter(SimulinkBlockType type,
                                          const std::string& name,
                                          SimulinkParameter& value);

        // Set default parameter for lines.
        void SetLineDefaultParameter(const std::string& name, SimulinkParameter& value);

        // Get default annotation parameter.
        SimulinkParameterPtr GetAnnotationDefaultParameter(const std::string& name) const;

        // Get names of annotation default parameters.
        std::set<std::string> GetAnnotationDefaultParameterNames() const;

        /**
         * Get a block specified by its full qualified name. The name must start
         * with the models name. This returns nullptr if the block was not
         * found.
         */
        SimulinkBlockPtr GetBlock(const std::string& blockId) const;

        // Get block default parameter.
        SimulinkParameterPtr GetBlockDefaultParameter(const std::string& name) const;

        /**
         * Get named default parameter for a given type. If a type-specific
         * parameter is defined, it is returned. Otherwise the block default (
         *  is returned.
         */
        SimulinkParameterPtr GetTypeBlockDefaultParameter(SimulinkBlockType type,
                                                          const std::string& name) const;

        // Get names of block default parameters.
        std::set<std::string> GetBlockDefaultParameterNames() const;

        // Get all the parameter names for a given block type.
        std::set<std::string> GetBlockDefaultParameterNames(SimulinkBlockType type) const;

        // This return an erro code InvalidOperation as models cannot have parents.
        NODISCARD ErrorCode SetParent(const SimulinkBlockPtr parent) override;

        // Get the configuration default parameter value by name, returns nullptr if not found.
        SimulinkParameterPtr GetConfigSetDefaultParameter(const std::string& config,
                                                          const std::string& name) const;

        // Get a configuration by it's name
        SimulinkConfigSetPtr GetConfigSet(const std::string& name) const;

        // Add a new configuration to the model
        NODISCARD ErrorCode AddConfigSet(const std::string& name,
                                         const SimulinkConfigSetPtr& config);

        // Set the value of a given parameter in a given configuration
        NODISCARD ErrorCode SetConfigSetParameter(const std::string& config,
                                                  const std::string& name,
                                                  SimulinkParameterPtr value);

        // Get the value of a given parameter in a given configuration
        SimulinkParameterPtr GetConfigSetParameter(const std::string& config,
                                                   const std::string& name) const;

        // Get Stateflow machine of this model (may be nullptr).
        StateflowMachinePtr GetStateflowMachine() const;

        SimulinkModelType GetModelType() const;
        std::string GetOriginId() const;
        std::string GetModelName() const;
        SimulinkModelInfo GetInfo() const;
        std::string ToString() const override;

        ~SimulinkModel() = default;

    private:
        friend class SimulinkModelSLXBuilder;
#if SLXIO_MDL
        friend class SimulinkModelMDLBuilder;
#endif
        std::string m_name;
        std::string m_originId;
        SimulinkModelType m_type;
        SimulinkModelInfo m_info;
        StateflowMachinePtr m_machine;
        std::vector<SimulinkBlockPtr> m_blocks;
        std::unordered_map<std::string, SimulinkParameterPtr> m_parameters;
        std::vector<SimulinkConfigSetPtr> m_configurations;
        std::vector<std::shared_ptr<ISimulinkElement>> m_children;
    };

}; // namespace slxio
