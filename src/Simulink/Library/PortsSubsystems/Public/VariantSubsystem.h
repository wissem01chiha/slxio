// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef VARIANTSUBSYSTEM_H
#define VARIANTSUBSYSTEM_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT VariantSubsystem : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        VariantSubsystem();

        /** Default Destructor */
        ~VariantSubsystem();

    private:
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // VARIANTSUBSYSTEM_H
