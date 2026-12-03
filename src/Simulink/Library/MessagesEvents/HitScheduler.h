// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#ifndef HITSCHEDULER_H
#define HITSCHEDULER_H

#include "ABINamespaceMacro.h"
#include "APIExportMacro.h"
#include "IBlockParameters.h"
#include "IBlockProperties.h"
#include "LibraryECH.h"
#include "PlatformTypes.h"

namespace slxio
{
    SLXIO_ABI_NAMESPACE_BEGIN

    class SLXIO_APIEXPORT HitScheduler : public IBlockParameters, public IBlockProperties
    {
    public:
        /** Default Constructor */
        HitScheduler();

        /** Default Destructor */
        ~HitScheduler();

        const std::string& GetHitscheduleroutputtype() const;
        void SetHitscheduleroutputtype(const std::string& value);

        const std::string& GetInitialbuffersize() const;
        void SetInitialbuffersize(const std::string& value);

        const std::string& GetFixedbuffer() const;
        void SetFixedbuffer(const std::string& value);

    private:
        std::string m_Hitscheduleroutputtype;

        std::string m_Initialbuffersize;

        std::string m_Fixedbuffer;
    };

    SLXIO_ABI_NAMESPACE_END
} // namespace slxio

#endif // HITSCHEDULER_H
