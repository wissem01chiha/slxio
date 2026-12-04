// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef UNITCONVERSION_H
#define UNITCONVERSION_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT UnitConversion : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        UnitConversion();

        /** Default Destructor */
        ~UnitConversion();

        const std::string& GetOutputtype() const;
        void SetOutputtype(const std::string& value);

    private:
        std::string m_Outputtype;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // UNITCONVERSION_H
