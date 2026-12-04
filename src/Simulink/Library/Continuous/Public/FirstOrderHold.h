// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef FIRSTORDERHOLD_H
#define FIRSTORDERHOLD_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT FirstOrderHold : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        FirstOrderHold();

        /** Default Destructor */
        ~FirstOrderHold();

        const std::string& GetInitialoutput() const;
        void SetInitialoutput(const std::string& value);

        const std::string& GetOutputalgorithm() const;
        void SetOutputalgorithm(const std::string& value);

        const std::string& GetErrortolerance() const;
        void SetErrortolerance(const std::string& value);

        const std::string& GetAllowcontinuousinput() const;
        void SetAllowcontinuousinput(const std::string& value);

    private:
        std::string m_Initialoutput;

        std::string m_Outputalgorithm;

        std::string m_Errortolerance;

        std::string m_Allowcontinuousinput;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // FIRSTORDERHOLD_H
