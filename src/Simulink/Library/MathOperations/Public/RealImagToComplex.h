// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef REALIMAGTOCOMPLEX_H
#define REALIMAGTOCOMPLEX_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT RealImagToComplex : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        RealImagToComplex();

        /** Default Destructor */
        ~RealImagToComplex();

        const std::string& GetInput() const;
        void SetInput(const std::string& value);

        const std::string& GetConstantpart() const;
        void SetConstantpart(const std::string& value);

        const std::string& GetSampletime() const;
        void SetSampletime(const std::string& value);

    private:
        std::string m_Input;

        std::string m_Constantpart;

        std::string m_Sampletime;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // REALIMAGTOCOMPLEX_H
