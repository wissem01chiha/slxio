// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef DATATYPECONVERSION_H
#define DATATYPECONVERSION_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT DataTypeConversion : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        DataTypeConversion();

        /** Default Destructor */
        ~DataTypeConversion();

        const std::string& GetOutmin() const;
        void SetOutmin(const std::string& value);

        const std::string& GetOutmax() const;
        void SetOutmax(const std::string& value);

        const std::string& GetOutdatatypestr() const;
        void SetOutdatatypestr(const std::string& value);

        const std::string& GetLockscale() const;
        void SetLockscale(const std::string& value);

        const std::string& GetConvertrealworld() const;
        void SetConvertrealworld(const std::string& value);

        const std::string& GetRndmeth() const;
        void SetRndmeth(const std::string& value);

        const std::string& GetSaturateonintegeroverflow() const;
        void SetSaturateonintegeroverflow(const std::string& value);

        const std::string& GetSampletime() const;
        void SetSampletime(const std::string& value);

    private:
        std::string m_Outmin;

        std::string m_Outmax;

        std::string m_Outdatatypestr;

        std::string m_Lockscale;

        std::string m_Convertrealworld;

        std::string m_Rndmeth;

        std::string m_Saturateonintegeroverflow;

        std::string m_Sampletime;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // DATATYPECONVERSION_H
