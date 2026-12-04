// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef SLIDERGAIN_H
#define SLIDERGAIN_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT SliderGain : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        SliderGain();

        /** Default Destructor */
        ~SliderGain();

        const std::string& GetGain() const;
        void SetGain(const std::string& value);

        const std::string& GetLow() const;
        void SetLow(const std::string& value);

        const std::string& GetHigh() const;
        void SetHigh(const std::string& value);

    private:
        std::string m_Gain;

        std::string m_Low;

        std::string m_High;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // SLIDERGAIN_H
