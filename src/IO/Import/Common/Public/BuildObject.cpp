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

#include "BuildObject.h"

namespace slxio
{
    BuildObject Aggregate(const std::vector<BuildObject>& objects)
    {
        BuildObject result{ErrorCode::Ok, nullptr, {}};
        for (const auto& obj : objects)
        {
            if (result.m_error == ErrorCode::Ok && obj.m_error != ErrorCode::Ok)
            {
                result.m_error = obj.m_error;
            }
            result.m_children.push_back(obj);
        }
        return result;
    }

    std::string Message(const BuildObject& object)
    {
        std::ostringstream oss;
        const std::error_code ec = make_error_code(object.m_error);
        oss << "[" << ec.value() << ", " << ec.message();
        if (!object.m_children.empty())
        {
            oss << ", [";
            bool first = true;
            for (const auto& child : object.m_children)
            {
                oss << (first ? "" : ", ") << Message(child);
                first = false;
            }
            oss << "]";
        }
        oss << "]";

        return oss.str();
    }

    BuildObject FirstError(const std::vector<BuildObject>& objects)
    {
        if (objects.empty())
        {
            return BuildObject{ErrorCode::Ok, nullptr, {}};
        }

        for (const auto& obj : objects)
        {
            if (obj.m_error != ErrorCode::Ok)
            {
                return obj;
            }
        }
        return BuildObject{ErrorCode::Ok, nullptr, {}};
    }

} // namespace slxio
