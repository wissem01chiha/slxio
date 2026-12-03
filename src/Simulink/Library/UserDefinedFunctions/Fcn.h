// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef FCN_H
#define FCN_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT Fcn : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        Fcn();

        /** Default Destructor */
        ~Fcn();

        const std::string& GetExpr() const;
        void SetExpr(const std::string& value);

        const std::string& GetSampletime() const;
        void SetSampletime(const std::string& value);

    private:
        std::string m_Expr;

        std::string m_Sampletime;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // FCN_H
