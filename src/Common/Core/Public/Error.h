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
#include "Compiler.h"

namespace slxio
{

    enum class ErrorCode : uint32_t
    {
        Ok = 0,
        FileSystemError,
        InvalidArgument,
        InvalidDataType,
        NotImplemented,
        InvalidSimulinkBlock,
        InvalidOperation,
        InvalidConfigSet,
        LoadGraphicalInterfaceFail,
        LoadCorePropertiesFail,
        LoadMwCorePropertiesFail,
        LoadMwCorePropertiesExtensionFail,
        LoadConfigSetInfoFail,
        LoadBlockDiagramFail,
        LoadModelDictionaryFail,
        LoadBdDefaultsFail,
        LoadScheduleEditorFail,
        LoadScheduleCoreFail,
        ParameterNotFound,
        InvalidParameterName,
        InvalidParameter,
        BlockAlreadyExists,
        ArchiveOpenFailed,
        ArchiveEntryNotFound,
        ArchiveSourceFailed,
        ArchiveReplaceFailed,
        ArchiveAddFailed,
        ArchiveRemoveFailed,
        ArchiveCloseFailed,
        InvalidXMLDocument,
        TypeCastFailed
    };

    /// Define a custom error category for  error codes
    class ErrorCategory final : public std::error_category
    {
    public:
        const char* name() const noexcept override;
        std::string message(int ev) const override;
    };

    /// Convert an ErrorCode to std::error_code.
    NODISCARD std::error_code make_error_code(ErrorCode error) noexcept;

    /// Return a reference to an error_category for custom error codes
    NODISCARD const std::error_category& make_error_category() noexcept;

}; // namespace slxio