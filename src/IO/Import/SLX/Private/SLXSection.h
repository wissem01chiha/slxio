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

#include <pugixml/pugixml.h>
#include "CommonPCH.h"
#include "ISection.h"

namespace slxio
{
    class SLXSection final : public ISection
    {
    public:
        SLXSection();
        explicit SLXSection(pugi::xml_node node);

        std::string GetParameter(const std::string& name) const override;
        std::vector<std::string> GetParameterNames() const override;
        pugi::xml_node GetNode() const;

        bool Empty() const;

        virtual ~SLXSection();

    protected:
        pugi::xml_node m_node;
    };

}; // namespace slxio
