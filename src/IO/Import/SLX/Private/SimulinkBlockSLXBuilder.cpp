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

#include "SimulinkBlockSLXBuilder.h"
#include "SimulinkParameterSLXBuilder.h"
#include "SLXParameter.h"
#include "CommonMacro.h"
#include "XMLDocumentObject.h"
#include "SLXSection.h"

namespace slxio

{
    BuildObject SimulinkBlockSLXBuilder::Build(const IObject& input)
    {
        const auto* blockNode = dynamic_cast<const SLXSection*>(&input);
        RETURN_IF_NULL(blockNode, {ErrorCode::InvalidArgument, nullptr, {}});
        const pugi::xml_node& node = blockNode->GetNode();
        RETURN_IF_EMPTY(node, {ErrorCode::InvalidXMLDocument, nullptr, {}});

        std::shared_ptr<SimulinkBlock> block = std::make_shared<SimulinkBlock>();
        BuildObject result;

        // parse the block type
        const char* ctype = node.attribute(SLXParameter::PARAM_BlockType).as_string();
        SimulinkBlockType stype = ParseSimulinkBlockType(ctype);
        block->SetType(stype);

        for (pugi::xml_node child : node.children())
        {
            if (child.type() == pugi::node_element &&
                std::string(child.name()) == SLXParameter::SECTION_Parameter)
            {
                SimulinkParameterSLXBuilder paramBuilder;
                SLXSection section(child);
                BuildObject paramBuildObject = paramBuilder.Build(section);
                result.m_children.push_back(paramBuildObject);
                const auto param =
                    std::dynamic_pointer_cast<SimulinkParameter>(paramBuildObject.m_output);
                if (param == nullptr)
                {
                    result.m_error = ErrorCode::TypeCastFailed;
                    return result;
                }
                block->SetDefaultParameter(node.attribute(SLXParameter::PARAM_Name).as_string(),
                                           param);
            }
        }
        result.m_output = block;
        return result;
    }

} // namespace slxio
