// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef PERMUTEMATRIX_H
#define PERMUTEMATRIX_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT PermuteMatrix : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        PermuteMatrix();

        /** Default Destructor */
        ~PermuteMatrix();

        const std::string& GetMode() const;
        void SetMode(const std::string& value);

        const std::string& GetZerooneidxmode() const;
        void SetZerooneidxmode(const std::string& value);

        const std::string& GetErrmode() const;
        void SetErrmode(const std::string& value);

        const std::string& GetCheckdims() const;
        void SetCheckdims(const std::string& value);

    private:
        std::string m_Mode;

        std::string m_Zerooneidxmode;

        std::string m_Errmode;

        std::string m_Checkdims;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // PERMUTEMATRIX_H
