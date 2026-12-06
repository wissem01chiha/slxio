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

namespace slxio
{

/* Casting macro */
#define STATIC_CAST(T, V) static_cast<T>(V)

/* Define type compare macro */
#define ASSERT_TYPE_EQUAL(T1, T2) static_assert(std::is_same_v<T1, T2>)

#define RETURN_IF_FALSE(condition, ...)                                                            \
    do                                                                                             \
    {                                                                                              \
        if (condition)                                                                             \
        {                                                                                          \
            return __VA_ARGS__;                                                                    \
        }                                                                                          \
    } while (false)

#define RETURN_IF_NULL(ptr, ...)                                                                   \
    do                                                                                             \
    {                                                                                              \
        if ((ptr) == nullptr)                                                                      \
        {                                                                                          \
            return __VA_ARGS__;                                                                    \
        }                                                                                          \
    } while (false)

#define RETURN_IF_EMPTY(node, ...)                                                                 \
    do                                                                                             \
    {                                                                                              \
        if ((node).empty())                                                                        \
        {                                                                                          \
            return __VA_ARGS__;                                                                    \
        }                                                                                          \
    } while (false)

#define RETURN_IF_ERROR(error, ...)                                                                \
    do                                                                                             \
    {                                                                                              \
        if ((error) != ErrorCode::Ok)                                                              \
        {                                                                                          \
            return __VA_ARGS__;                                                                    \
        }                                                                                          \
    } while (false)

}; // namespace slxio