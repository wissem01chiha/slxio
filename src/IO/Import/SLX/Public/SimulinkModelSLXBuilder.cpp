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

#include "SimulinkModelSLXBuilder.h"
#include "SimulinkConfigSetSLXBuilder.h"
#include "XMLDocumentObject.h"
#include "SLXParameter.h"
#include "CommonMacro.h"

namespace slxio
{
    BuildObject SimulinkModelSLXBuilder::Build(const IObject& input)
    {
        const auto* blockdiagram = dynamic_cast<const XMLDocumentObject*>(&input);
        RETURN_IF_NULL(blockdiagram, {ErrorCode::InvalidArgument, nullptr, {}});

        const pugi::xml_document& doc = blockdiagram->GetDocument();
        // check if the document is empty
        RETURN_IF_EMPTY(doc, {ErrorCode::InvalidXMLDocument, nullptr, {}});

        // check for model information node
        pugi::xml_node modelNode = doc.child(SLXParameter::SECTION_ModelInformation);
        RETURN_IF_EMPTY(modelNode, {ErrorCode::InvalidXMLDocument, nullptr, {}});

        pugi::xml_node modelSection = modelNode.child(SLXParameter::SECTION_Model);
        RETURN_IF_EMPTY(modelSection, {ErrorCode::InvalidXMLDocument, nullptr, {}});

        std::shared_ptr<SimulinkModel> model = std::make_shared<SimulinkModel>();

        return BuildObject{ErrorCode::Ok, model, {}};
    }

} // namespace slxio