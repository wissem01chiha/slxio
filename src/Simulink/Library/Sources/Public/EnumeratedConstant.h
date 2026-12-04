// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef ENUMERATEDCONSTANT_H
#define ENUMERATEDCONSTANT_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT EnumeratedConstant : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        EnumeratedConstant();

        /** Default Destructor */
        ~EnumeratedConstant();

        const std::string& GetOutdatatypestr() const;
        void SetOutdatatypestr(const std::string& value);

        const std::string& GetValue() const;
        void SetValue(const std::string& value);

        const std::string& GetSampletime() const;
        void SetSampletime(const std::string& value);

    private:
        std::string m_Outdatatypestr;

        std::string m_Value;

        std::string m_Sampletime;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // ENUMERATEDCONSTANT_H
