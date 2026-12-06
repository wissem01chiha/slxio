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

#include "SimulinkObjectSLXBuilder.h"
#include "SimulinkArraySLXBuilder.h"
#include "SimulinkParameterSLXBuilder.h"
#include "SLXParameter.h"
#include "SLXSection.h"

namespace slxio
{
    namespace
    {
        ErrorCode ReadObjectNode(pugi::xml_node node,
                                 SimulinkObject& object,
                                 SimulinkParameterSLXBuilder& parameterBuilder,
                                 SimulinkArraySLXBuilder& arrayBuilder,
                                 bool& missingDataType)
        {
            if (!node || node.type() != pugi::node_element ||
                node.name() != std::string_view(SLXParameter::SECTION_Object))
            {
                return ErrorCode::InvalidArgument;
            }

            const pugi::xml_attribute idAttribute = node.attribute(SLXParameter::PARAM_ObjectID);
            if (idAttribute)
            {
                const std::string_view idText(idAttribute.value());
                unsigned long long parsedId = 0;
                const auto parseResult =
                    std::from_chars(idText.data(), idText.data() + idText.size(), parsedId);
                if (parseResult.ec != std::errc() ||
                    parseResult.ptr != idText.data() + idText.size())
                {
                    return ErrorCode::InvalidArgument;
                }
                object.SetIndex(std::to_string(parsedId));
            }

            object.SetName(node.attribute(SLXParameter::PARAM_PropName).as_string());
            object.SetClassName(node.attribute(SLXParameter::PARAM_ClassName).as_string());
            object.SetVersion(node.attribute(SLXParameter::PARAM_Version).as_string());

            for (pugi::xml_node child = node.first_child(); child; child = child.next_sibling())
            {
                if (child.type() != pugi::node_element)
                {
                    continue;
                }

                if (child.name() == std::string_view(SLXParameter::SECTION_Parameter))
                {
                    BuildObject parameterResult = parameterBuilder.Build(SLXSection(child));
                    if (parameterResult.m_error != ErrorCode::Ok)
                    {
                        auto parameterObject =
                            std::dynamic_pointer_cast<SimulinkParameter>(parameterResult.m_output);
                        if (parameterResult.m_error == ErrorCode::InvalidDataType &&
                            parameterObject != nullptr)
                        {
                            missingDataType = true;
                            object.SetParameter(parameterObject->GetValue(), parameterObject);
                            continue;
                        }
                        return parameterResult.m_error;
                    }

                    auto parameterObject =
                        std::dynamic_pointer_cast<SimulinkParameter>(parameterResult.m_output);
                    if (parameterObject == nullptr)
                    {
                        return ErrorCode::InvalidArgument;
                    }
                    object.SetParameter(parameterObject->GetValue(), parameterObject);
                    continue;
                }

                if (child.name() == std::string_view(SLXParameter::SECTION_Object))
                {
                    auto nestedObject = std::make_shared<SimulinkObject>();
                    const ErrorCode result =
                        ReadObjectNode(child, *nestedObject, parameterBuilder, arrayBuilder,
                                       missingDataType);
                    if (result != ErrorCode::Ok)
                    {
                        return result;
                    }
                    object.AddChild(nestedObject);
                }
                else if (child.name() == std::string_view(SLXParameter::SECTION_Array))
                {
                    BuildObject arrayResult = arrayBuilder.Build(SLXSection(child));
                    if (arrayResult.m_error != ErrorCode::Ok)
                    {
                        return arrayResult.m_error;
                    }

                    auto arrayObject =
                        std::dynamic_pointer_cast<SimulinkArray>(arrayResult.m_output);
                    if (arrayObject == nullptr)
                    {
                        return ErrorCode::InvalidArgument;
                    }
                    object.AddChild(arrayObject);
                }
            }

            return missingDataType ? ErrorCode::InvalidDataType : ErrorCode::Ok;
        }
    } // namespace

    BuildObject SimulinkObjectSLXBuilder::Build(const IObject& input)
    {
        const auto* sectionInput = dynamic_cast<const SLXSection*>(&input);
        if (sectionInput == nullptr)
        {
            return {ErrorCode::InvalidArgument, nullptr, {}};
        }

        auto object = std::make_shared<SimulinkObject>();
        SimulinkParameterSLXBuilder parameterBuilder;
        SimulinkArraySLXBuilder arrayBuilder;
        bool missingDataType = false;
        const ErrorCode result = ReadObjectNode(sectionInput->GetNode(), *object,
                                                parameterBuilder, arrayBuilder, missingDataType);
        if (result != ErrorCode::Ok)
        {
            if (missingDataType)
                return {result, object, {}};
            return {result, nullptr, {}};
        }

        return {ErrorCode::Ok, object, {}};
    }
} // namespace slxio
