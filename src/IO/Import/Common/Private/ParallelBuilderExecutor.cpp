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

#include "ParallelBuilderExecutor.h"
#include <exception>
#include <thread>

namespace slxio
{
    BuildObject ParallelBuilderExecutor::Execute(const std::vector<BuilderTask>& tasks) const
    {
        if (tasks.empty())
        {
            return BuildObject{ErrorCode::Ok, nullptr, {}};
        }
        for (const auto& task : tasks)
        {
            if (task.m_builder == nullptr || task.m_input == nullptr)
            {
                return BuildObject{ErrorCode::InvalidArgument, nullptr, {}};
            }
        }

        std::vector<BuildObject> results(tasks.size());
        std::vector<std::thread> threads;
        threads.reserve(tasks.size());

        return Aggregate(results);
    }

}; // namespace slxio