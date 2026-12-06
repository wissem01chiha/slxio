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
#include "IObject.h"
#include <pugixml.h>

namespace slxio
{
    class XMLDocumentObject : public IObject
    {
    public:
        XMLDocumentObject() = default;
        explicit XMLDocumentObject(pugi::xml_document&& doc);
        XMLDocumentObject(const XMLDocumentObject&) = delete;
        XMLDocumentObject& operator=(const XMLDocumentObject&) = delete;
        XMLDocumentObject(XMLDocumentObject&&) = default;
        XMLDocumentObject& operator=(XMLDocumentObject&&) = default;

        pugi::xml_document& GetDocument();
        const pugi::xml_document& GetDocument() const;
        bool Empty() const;

    private:
        pugi::xml_document m_doc;
    };

} // namespace slxio
