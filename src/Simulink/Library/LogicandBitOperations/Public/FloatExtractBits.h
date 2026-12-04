// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef FLOATEXTRACTBITS_H
#define FLOATEXTRACTBITS_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT FloatExtractBits : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        FloatExtractBits();

        /** Default Destructor */
        ~FloatExtractBits();

        const std::string& GetOutputmode() const;
        void SetOutputmode(const std::string& value);

        const std::string& GetBitrange() const;
        void SetBitrange(const std::string& value);

    private:
        std::string m_Outputmode;

        std::string m_Bitrange;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // FLOATEXTRACTBITS_H
