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

#include "SimulinkConfigSetCollection.h"

namespace slxio
{

    namespace
    {
        template <typename ConfigSet>
        ConfigSetCollectionResult AddConfigSet(std::map<std::string, SimulinkConfigSet>& configSets,
                                               ConfigSet&& configSet)
        {
            if (configSet.GetName().empty())
            {
                return ConfigSetCollectionResult::InvalidName;
            }

            const std::string name = configSet.GetName();
            const auto inserted = configSets.emplace(name, std::forward<ConfigSet>(configSet));
            return inserted.second ? ConfigSetCollectionResult::Success
                                   : ConfigSetCollectionResult::AlreadyExists;
        }
    } // namespace

    ConfigSetCollectionResult SimulinkConfigSetCollection::Add(const SimulinkConfigSet& configSet)
    {
        return AddConfigSet(m_configSets, configSet);
    }

    ConfigSetCollectionResult SimulinkConfigSetCollection::Add(SimulinkConfigSet&& configSet)
    {
        return AddConfigSet(m_configSets, std::move(configSet));
    }

    ConfigSetCollectionResult SimulinkConfigSetCollection::Remove(const std::string& name)
    {
        const auto found = m_configSets.find(name);
        if (found == m_configSets.end())
        {
            return ConfigSetCollectionResult::NotFound;
        }

        m_configSets.erase(found);
        if (m_activeName == name)
        {
            m_activeName.clear();
        }
        return ConfigSetCollectionResult::Success;
    }

    ConfigSetCollectionResult SimulinkConfigSetCollection::Rename(const std::string& name,
                                                                  std::string newName)
    {
        if (newName.empty())
        {
            return ConfigSetCollectionResult::InvalidName;
        }

        const auto existing = m_configSets.find(name);
        if (existing == m_configSets.end())
        {
            return ConfigSetCollectionResult::NotFound;
        }
        if (name == newName)
        {
            return ConfigSetCollectionResult::Success;
        }
        if (m_configSets.find(newName) != m_configSets.end())
        {
            return ConfigSetCollectionResult::AlreadyExists;
        }

        SimulinkConfigSet configSet(existing->second);
        const bool wasActive = m_activeName == name;
        std::string renamedActive;
        if (wasActive)
        {
            renamedActive = newName;
        }
        configSet.SetName(newName);

        const auto inserted = m_configSets.emplace(newName, std::move(configSet));
        if (!inserted.second)
        {
            return ConfigSetCollectionResult::AlreadyExists;
        }
        m_configSets.erase(existing);
        if (wasActive)
        {
            m_activeName = std::move(renamedActive);
        }
        return ConfigSetCollectionResult::Success;
    }

    ConfigSetCollectionResult SimulinkConfigSetCollection::SetActive(const std::string& name)
    {
        if (m_configSets.find(name) == m_configSets.end())
        {
            return ConfigSetCollectionResult::NotFound;
        }

        m_activeName = name;
        return ConfigSetCollectionResult::Success;
    }

    void SimulinkConfigSetCollection::ClearActive() noexcept
    {
        m_activeName.clear();
    }

    SimulinkConfigSet* SimulinkConfigSetCollection::Find(const std::string& name) noexcept
    {
        const auto found = m_configSets.find(name);
        return found == m_configSets.end() ? nullptr : &found->second;
    }

    const SimulinkConfigSet*
    SimulinkConfigSetCollection::Find(const std::string& name) const noexcept
    {
        const auto found = m_configSets.find(name);
        return found == m_configSets.end() ? nullptr : &found->second;
    }

    SimulinkConfigSet* SimulinkConfigSetCollection::GetActive() noexcept
    {
        return Find(m_activeName);
    }

    const SimulinkConfigSet* SimulinkConfigSetCollection::GetActive() const noexcept
    {
        return Find(m_activeName);
    }

    const std::string& SimulinkConfigSetCollection::GetActiveName() const noexcept
    {
        return m_activeName;
    }

    const SimulinkConfigSetCollection::ConfigSetMap&
    SimulinkConfigSetCollection::GetConfigSets() const noexcept
    {
        return m_configSets;
    }

    bool SimulinkConfigSetCollection::Empty() const noexcept
    {
        return m_configSets.empty();
    }

    std::size_t SimulinkConfigSetCollection::Size() const noexcept
    {
        return m_configSets.size();
    }

} // namespace slxio
