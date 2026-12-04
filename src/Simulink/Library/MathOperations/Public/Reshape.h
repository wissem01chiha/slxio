// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef RESHAPE_H
#define RESHAPE_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT Reshape : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        Reshape();

        /** Default Destructor */
        ~Reshape();

        const std::string& GetOutputdimensionality() const;
        void SetOutputdimensionality(const std::string& value);

        const std::string& GetOutputdimensions() const;
        void SetOutputdimensions(const std::string& value);

    private:
        std::string m_Outputdimensionality;

        std::string m_Outputdimensions;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // RESHAPE_H
