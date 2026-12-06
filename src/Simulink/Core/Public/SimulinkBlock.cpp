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

#include "SimulinkBlock.h"
#include "SimulinkInPort.h"
#include "SimulinkOutPort.h"
#include "SimulinkAnnotation.h"
#include "SimulinkParameter.h"

namespace slxio
{
    SimulinkBlock::SimulinkBlock()
        : m_type(SimulinkBlockType::NotSupported), m_index(""),
          m_category(SimulinkBlockCategory::NotSupported), m_model(nullptr)
    {
    }
    SimulinkBlock::SimulinkBlock(const SimulinkBlockType& type)
        : m_type(type), m_index(""), m_model(nullptr),
          m_category(SimulinkBlockCategory::NotSupported) {};

    SimulinkBlock::SimulinkBlock(const SimulinkBlock& origBlock)
        : SimulinkElement(origBlock), m_index(origBlock.m_index), m_name(origBlock.m_name),
          m_type(origBlock.m_type), m_category(origBlock.m_category), m_model(origBlock.m_model),
          m_annotations(origBlock.m_annotations), m_parameters(origBlock.m_parameters),
          m_subBlocks(origBlock.m_subBlocks), m_inPorts(origBlock.m_inPorts),
          m_outPorts(origBlock.m_outPorts)
    {
    }

    SimulinkBlock::~SimulinkBlock()
    {
    }

    std::vector<std::shared_ptr<ISimulinkElement>> SimulinkBlock::GetChildren() const
    {
        return {};
    }

    std::shared_ptr<SimulinkModel> SimulinkBlock::GetModel() const
    {
        return m_model;
    }

    std::string SimulinkBlock::ToString() const
    {
        std::ostringstream oss;

        oss << "SimulinkBlock[Index=" << m_index << ", Name=" << m_name
            << ", Type=" << slxio::ToString(m_type) << ", Category=" << slxio::ToString(m_category)
            << ", InPorts=" << m_inPorts.size() << ", OutPorts=" << m_outPorts.size();

        oss << ", Parameters=[";
        bool first = true;
        for (const auto& [name, value] : m_parameters)
        {
            oss << (first ? "" : ", ") << name;
            first = false;
        }
        oss << "]";

        oss << ", SubBlocks=[";
        first = true;
        for (const auto& [index, subBlock] : m_subBlocks)
        {
            if (subBlock != nullptr)
            {
                oss << (first ? "" : ", ") << subBlock->ToString();
                first = false;
            }
        }
        oss << "]]";

        return oss.str();
    }

    std::string SimulinkBlock::GetName() const
    {
        return m_name;
    }

    SimulinkBlockType SimulinkBlock::GetType() const
    {
        return m_type;
    }

    std::string SimulinkBlock::GetIndex() const
    {
        return m_index;
    }

    SimulinkBlockCategory SimulinkBlock::GetBlockCategory() const
    {
        return m_category;
    }

    std::string SimulinkBlock::GetResolvedType()
    {
        return std::string();
    }

    bool SimulinkBlock::HasSubBlocks() const
    {
        return !m_subBlocks.empty();
    }

    bool SimulinkBlock::operator<(const SimulinkBlock& other) const
    {
        return m_index < other.m_index;
    }

    void SimulinkBlock::SetType(const SimulinkBlockType& type)
    {
        m_type = type;
    }

    void SimulinkBlock::SetDefaultParameter(const std::string& name, SimulinkParameter& value)
    {
        m_parameters.insert({name, std::make_shared<SimulinkParameter>(value)});
    }

    void SimulinkBlock::SetDefaultParameter(const std::string& name, SimulinkParameterPtr value)
    {
        m_parameters.insert({name, std::move(value)});
    }

    ErrorCode SimulinkBlock::AddSubBlock(const SimulinkBlock& subBlock)
    {
        auto it = m_subBlocks.find(subBlock.GetIndex());
        if (it != m_subBlocks.end())
        {
            return ErrorCode::BlockAlreadyExists;
        }
        m_subBlocks[subBlock.GetIndex()] = std::make_shared<SimulinkBlock>(subBlock);
        return ErrorCode::Ok;
    }

    ErrorCode SimulinkBlock::SetParent(const std::shared_ptr<SimulinkBlock> parent)
    {
        if (parent == nullptr)
        {
            return ErrorCode::InvalidSimulinkBlock;
        }
        return parent->AddSubBlock(*this);
    }

    std::shared_ptr<SimulinkBlock> SimulinkBlock::GetSubBlock(const std::string& name)
    {
        for (const auto& [key, value] : m_subBlocks)
        {
            if (key == name)
            {
                return value;
            }
        }
        return nullptr;
    }

    std::set<SimulinkBlock> SimulinkBlock::GetSubBlocks() const
    {
        std::set<SimulinkBlock> subBlocks;
        for (const auto& [index, subBlock] : m_subBlocks)
        {
            if (subBlock != nullptr)
            {
                subBlocks.insert(*subBlock);
            }
        }
        return subBlocks;
    }

    void SimulinkBlock::Remove()
    {
        return;
    }

    void SimulinkBlock::Detach()
    {
        m_model.reset();
    }

}; // namespace slxio