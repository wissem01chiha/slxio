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

#include "SimulinkModel.h"
#include "SimulinkParameter.h"
#include "SimulinkConfigSet.h"
#include "StateflowMachine.h"

namespace slxio
{

    SimulinkModel::SimulinkModel() : m_type(SimulinkModelType::Model)
    {
    }

    SimulinkModel::SimulinkModel(SimulinkModelType type, const std::string& name)
        : m_type(type), m_name(name)
    {
    }

    SimulinkModel::SimulinkModel(SimulinkModelType type, std::string&& name)
        : m_type(type), m_name(std::move(name))
    {
    }

    std::string SimulinkModel::ToString() const
    {
        std::ostringstream oss;
        oss << "SimulinkModel[Name=" << m_name << ", OriginId=" << m_originId
            << ", Type=" << slxio::ToString(m_type);

        oss << ", Blocks=[";
        bool first = true;
        for (const auto& block : m_blocks)
        {
            if (block != nullptr)
            {
                oss << (first ? "" : ", ") << block->ToString();
                first = false;
            }
        }
        oss << "]";

        oss << ", ConfigSets=[";
        first = true;
        for (const auto& config : m_configurations)
        {
            if (config != nullptr)
            {
                oss << (first ? "" : ", ") << config->GetName();
                first = false;
            }
        }
        oss << "]";

        oss << ", Parameters=[";
        first = true;
        for (const auto& [key, value] : m_parameters)
        {
            if (value != nullptr)
            {
                oss << (first ? "" : ", ") << key << "=" << value->ToString();
                first = false;
            }
        }
        oss << "]]";

        return oss.str();
    }

    std::shared_ptr<SimulinkModel> SimulinkModel::GetModel() const
    {
        return nullptr;
    }

    std::vector<std::shared_ptr<ISimulinkElement>> SimulinkModel::GetChildren() const
    {
        return m_children;
    }

    SimulinkParameterPtr SimulinkModel::GetTypeBlockDefaultParameter(SimulinkBlockType type,
                                                                     const std::string& name) const
    {
        if (name.empty())
        {
            return nullptr;
        }
        return SimulinkParameterPtr();
    }

    void SimulinkModel::SetBlockDefaultParameter(const std::string& name, SimulinkParameter& value)
    {
        if (name.empty())
        {
            return;
        }
        for (auto block : m_blocks)
        {
            if (block)
            {
                block->SetDefaultParameter(name, value);
            }
        }
    }

    void SimulinkModel::SetBlockTypeDefaultParameter(SimulinkBlockType type,
                                                     const std::string& name,
                                                     SimulinkParameter& value)
    {
    }

    std::set<std::string> SimulinkModel::GetBlockDefaultParameterNames() const
    {
        std::set<std::string> s;
        for (auto block : m_blocks)
        {
            if (block)
            {
                s.insert(block->GetName());
            }
        }
        return s;
    }

    std::set<std::string> SimulinkModel::GetBlockDefaultParameterNames(SimulinkBlockType type) const
    {
        std::set<std::string> s;
        for (auto block : m_blocks)
        {
            if (block && block->GetType() == type)
            {
                s.insert(block->GetName());
            }
        }
        return s;
    }

    NODISCARD ErrorCode SimulinkModel::SetParent(const SimulinkBlockPtr parent)
    {
        return ErrorCode::InvalidOperation;
    }

    SimulinkParameterPtr SimulinkModel::GetConfigSetDefaultParameter(const std::string& config,
                                                                     const std::string& name) const
    {
        if (name.empty())
        {
            return nullptr;
        }
        SimulinkParameterPtr parameter = GetConfigSetParameter(config, name);
        return parameter;
    }

    StateflowMachinePtr SimulinkModel::GetStateflowMachine() const
    {
        return m_machine;
    }

    SimulinkModelType SimulinkModel::GetModelType() const
    {
        return m_type;
    }

    std::string SimulinkModel::GetOriginId() const
    {
        return m_originId;
    }

    std::string SimulinkModel::GetModelName() const
    {
        return m_name;
    }

    SimulinkModelInfo SimulinkModel::GetInfo() const
    {
        return m_info;
    }

    SimulinkConfigSetPtr SimulinkModel::GetConfigSet(const std::string& name) const
    {
        for (const auto& config : m_configurations)
        {
            if (config != nullptr && config->GetName() == name)
            {
                return config;
            }
        }
        return nullptr;
    }

    NODISCARD ErrorCode SimulinkModel::AddConfigSet(const std::string& name,
                                                    const SimulinkConfigSetPtr& config)
    {
        if (name.empty())
        {
            return ErrorCode::InvalidParameterName;
        }
        if (config == nullptr)
        {
            return ErrorCode::InvalidConfigSet;
        }

        config->SetName(name);
        m_configurations.push_back(config);
        return ErrorCode::Ok;
    }

    SimulinkParameterPtr SimulinkModel::GetConfigSetParameter(const std::string& config,
                                                              const std::string& name) const
    {
        if (config.empty() || name.empty())
        {
            return nullptr;
        }

        const std::string qualifiedKey = config + "::" + name;
        const auto it = m_parameters.find(qualifiedKey);
        if (it != m_parameters.end())
        {
            return it->second;
        }
        return nullptr;
    }

    NODISCARD ErrorCode SimulinkModel::SetConfigSetParameter(const std::string& config,
                                                             const std::string& name,
                                                             SimulinkParameterPtr value)
    {
        if (config.empty())
        {
            return ErrorCode::InvalidParameterName;
        }
        if (name.empty() || value == nullptr)
        {
            return ErrorCode::ParameterNotFound;
        }

        const auto configSet = GetConfigSet(config);
        if (configSet == nullptr)
        {
            return ErrorCode::ParameterNotFound;
        }

        const std::string qualifiedKey = config + "::" + name;
        m_parameters[qualifiedKey] = std::move(value);
        return ErrorCode::Ok;
    }

    void SimulinkModel::SetLineDefaultParameter(const std::string& name, SimulinkParameter& value)
    {
        if (name.empty())
        {
            return;
        }
    }

    SimulinkParameterPtr SimulinkModel::GetAnnotationDefaultParameter(const std::string& name) const
    {
        if (name.empty())
        {
            return nullptr;
        }
        return SimulinkParameterPtr();
    }

    std::set<std::string> SimulinkModel::GetAnnotationDefaultParameterNames() const
    {
        return std::set<std::string>();
    }

    SimulinkBlockPtr SimulinkModel::GetBlock(const std::string& blockId) const
    {
        if (blockId.empty())
        {
            return nullptr;
        }
        return SimulinkBlockPtr();
    }
    SimulinkParameterPtr SimulinkModel::GetBlockDefaultParameter(const std::string& name) const
    {
        if (name.empty())
        {
            return nullptr;
        }
        return SimulinkParameterPtr();
    }
}; // namespace slxio
