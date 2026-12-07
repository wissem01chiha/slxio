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

#include "SimulinkConfigSetSLXBuilder.h"
#include "SimulinkArraySLXBuilder.h"
#include "SimulinkConfigSetComponent.h"
#include "SLXSection.h"
#include "CommonMacro.h"
#include "SimulinkConfigSet.h"
#include "SLXParameter.h"

namespace slxio
{

    BuildObject SimulinkConfigSetSLXBuilder::Build(const IObject& input)
    {
        const auto* sectionInput = dynamic_cast<const SLXSection*>(&input);
        RETURN_IF_NULL(sectionInput, {ErrorCode::InvalidArgument, nullptr, {}});

        const pugi::xml_node node = sectionInput->GetNode();
        pugi::xml_node configSetNode = node;
        RETURN_IF_FALSE(!node || node.type() != pugi::node_element,
                        {ErrorCode::InvalidArgument, nullptr, {}});

        BuildObject result;

        if (node.name() == std::string_view(SLXParameter::SECTION_ConfigSet))
        {
            configSetNode = node.child(SLXParameter::SECTION_Object);
        }
        if (!configSetNode || configSetNode.type() != pugi::node_element ||
            configSetNode.name() != std::string_view(SLXParameter::SECTION_Object))
        {
            return {ErrorCode::InvalidArgument, nullptr, {}};
        }

        SimulinkConfigSet configSet("Configuration");
        for (pugi::xml_node child = configSetNode.first_child(); child;
             child = child.next_sibling())
        {
            if (child.type() != pugi::node_element)
            {
                continue;
            }

            if (child.name() == std::string_view(SLXParameter::SECTION_Parameter))
            {
                const pugi::xml_attribute nameAttribute = child.attribute(SLXParameter::PARAM_Name);
                if (!nameAttribute)
                {
                    return {ErrorCode::InvalidArgument, nullptr, {}};
                }
                configSet.SetParam(nameAttribute.as_string(), child.child_value());
                continue;
            }

            if (child.name() != std::string_view(SLXParameter::SECTION_Array) ||
                std::string_view(child.attribute(SLXParameter::PARAM_PropName).as_string()) !=
                    "Components")
            {
                continue;
            }

            for (pugi::xml_node componentNode = child.first_child(); componentNode;
                 componentNode = componentNode.next_sibling())
            {
                if (componentNode.type() != pugi::node_element ||
                    componentNode.name() != std::string_view(SLXParameter::SECTION_Object))
                {
                    continue;
                }

                const std::string className =
                    componentNode.attribute(SLXParameter::PARAM_ClassName).as_string();
                if (className.empty())
                {
                    return {ErrorCode::InvalidArgument, nullptr, {}};
                }

                SimulinkConfigSetComponent& component =
                    configSet.GetOrCreateComponent(className, className);
                for (pugi::xml_node parameterNode = componentNode.first_child(); parameterNode;
                     parameterNode = parameterNode.next_sibling())
                {
                    if (parameterNode.type() != pugi::node_element ||
                        parameterNode.name() != std::string_view(SLXParameter::SECTION_Parameter))
                    {
                        continue;
                    }

                    const pugi::xml_attribute nameAttribute =
                        parameterNode.attribute(SLXParameter::PARAM_Name);
                    if (!nameAttribute)
                    {
                        return {ErrorCode::InvalidArgument, nullptr, {}};
                    }
                    component.SetParam(nameAttribute.as_string(), parameterNode.child_value());
                }
            }
        }

        result.m_output = std::make_shared<SimulinkConfigSet>(std::move(configSet));
        return result;
    }
}; // namespace slxio