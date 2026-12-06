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

#include "SimulinkParameterSLXBuilder.h"
#include "SLXParameter.h"
#include "SLXSection.h"
#include "StringObject.h"

namespace slxio
{

    BuildObject SimulinkParameterSLXBuilder::Build(const IObject& input)
    {
        const auto* sectionInput = dynamic_cast<const SLXSection*>(&input);
        if (sectionInput == nullptr)
        {
            return {ErrorCode::InvalidArgument, nullptr, {}};
        }

        const pugi::xml_node node = sectionInput->GetNode();
        if (!node || node.type() != pugi::node_element ||
            node.name() != std::string_view(SLXParameter::SECTION_Parameter))
        {
            return {ErrorCode::InvalidArgument, nullptr, {}};
        }

        SimulinkDataType dataType = SimulinkDataType::Auto;
        const char* classname = node.attribute(SLXParameter::PARAM_Class).as_string();
        if (classname == nullptr || *classname == '\0')
        {
            auto parameter = std::make_shared<SimulinkParameter>(node.child_value());
            parameter->SetSimulinkDataType(dataType);
            return {ErrorCode::InvalidDataType, parameter, {}};
        }

        const auto parsedDataType = ParseSimulinkDataType(classname);
        if (!parsedDataType)
        {
            return {ErrorCode::InvalidDataType, nullptr, {}};
        }

        dataType = *parsedDataType;

        auto parameter = std::make_shared<SimulinkParameter>(node.child_value());
        parameter->SetSimulinkDataType(dataType);

        return {ErrorCode::Ok, parameter, {}};
    };

}; // namespace slxio
