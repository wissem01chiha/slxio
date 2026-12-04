// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef COUNTERFREERUNNING_H
#define COUNTERFREERUNNING_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT CounterFreeRunning : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        CounterFreeRunning();

        /** Default Destructor */
        ~CounterFreeRunning();

        const std::string& GetNumbits() const;
        void SetNumbits(const std::string& value);

        const std::string& GetTsamp() const;
        void SetTsamp(const std::string& value);

    private:
        std::string m_Numbits;

        std::string m_Tsamp;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // COUNTERFREERUNNING_H
