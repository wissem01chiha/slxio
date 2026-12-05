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

namespace slxio
{
    typedef struct BuildObject BuildObject;

    struct BuildObject
    {
        ErrorCode m_error = ErrorCode::Ok;
        std::shared_ptr<IObject> m_output = nullptr;
        std::vector<BuildObject> m_children;
    };

    // Append the outcome from many builders into a single outcome
    BuildObject Aggregate(const std::vector<BuildObject>& objects);

    // Provide a way to log the build outcome from collected error codes, 
    // this only logs the error code and message, it does not log the output object.
    // forward to message function in error category
    std::string Message(const BuildObject& object);

    // Return the first non-ok BuildObject and it's error code, if 
    // all BuildObjects are ok, return a BuildObject with ErrorCode::Ok
    BuildObject FirstError(const std::vector<BuildObject>& objects);

}; // namespace slxio