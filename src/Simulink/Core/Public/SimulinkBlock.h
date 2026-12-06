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
#include "Compiler.h"
#include "Error.h"
#include "SimulinkElement.h"
#include "SimulinkBlockType.h"
#include "SimulinkBlockCategory.h"

namespace slxio
{
    class SimulinkInPort;
    class SimulinkOutPort;
    class SimulinkAnnotation;
    class SimulinkModel;
    class SimulinkParameter;

    using SimulinkParameterPtr = std::shared_ptr<SimulinkParameter>;

    class SimulinkBlock : public SimulinkElement
    {
    public:
        SimulinkBlock();
        explicit SimulinkBlock(const SimulinkBlockType& type);
        SimulinkBlock(const SimulinkBlock& origBlock);
        ~SimulinkBlock();

        // overrides
        std::vector<std::shared_ptr<ISimulinkElement>> GetChildren() const override;
        std::shared_ptr<SimulinkModel> GetModel() const override;
        std::string ToString() const override;

        std::string GetName() const;
        SimulinkBlockType GetType() const;
        std::string GetIndex() const;
        SimulinkBlockCategory GetBlockCategory() const;

        /**
         * If this block is of type 'Reference' this returns
         * Reference;source type of the reference. Otherwise
         * this just returns the type of the block.
         */
        std::string GetResolvedType();
        bool HasSubBlocks() const;

        /** Orders blocks by their index, matching how sub blocks are keyed. */
        bool operator<(const SimulinkBlock& other) const;

        void SetType(const SimulinkBlockType& type);

        void SetDefaultParameter(const std::string& name, SimulinkParameter& value);
        void SetDefaultParameter(const std::string& name, SimulinkParameterPtr value);

        NODISCARD ErrorCode AddSubBlock(const SimulinkBlock& subBlock);
        virtual ErrorCode SetParent(const std::shared_ptr<SimulinkBlock> parent);
        
        /**
         * Get named sub block or nullptr if no sub block with the given
         * name is present.
         */
        std::shared_ptr<SimulinkBlock> GetSubBlock(const std::string& name);

        /**
         * Returns copies of the direct sub blocks, ordered by block index.
         * Copies share their own sub blocks, ports and parameters with the originals.
         */
        std::set<SimulinkBlock> GetSubBlocks() const;
        
        /**
         * Unlinks this object from the simulink tree. Also removes all sub-blocks,
         * ports and annotations
         */
        void Remove();

        /**
         * Unlinks this object from the simulink tree. Unlike remove() does
         * not unlink sub-blocks, ports and annotations.
         */
        void Detach();

    private:
        std::string m_index;
        std::string m_name;
        SimulinkBlockType m_type;
        SimulinkBlockCategory m_category;
        std::shared_ptr<SimulinkModel> m_model;
        std::vector<SimulinkAnnotation> m_annotations;
        std::unordered_map<std::string, SimulinkParameterPtr> m_parameters;
        std::unordered_map<std::string, std::shared_ptr<SimulinkBlock>> m_subBlocks;
        std::unordered_map<std::string, std::shared_ptr<SimulinkInPort>> m_inPorts;
        std::unordered_map<std::string, std::shared_ptr<SimulinkOutPort>> m_outPorts;
    };

}; // namespace slxio