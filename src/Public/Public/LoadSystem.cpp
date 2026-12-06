/*
 * Copyright 2025-2026 Wissem Chiha
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "Common.h"
#include "SimulinkModel.h"
#include "SimulinkModelSLXBuilder.h"
#include "SimulinkFile.h"
#include "CommonMacro.h"
#include "SimulinkFileLoader.h"
#if SLXIO_MDL
#include "SimulinkModelMDLBuilder.h"
#include "MDLFileLoader.h"
#endif
#include "Archive.h"
#include "Tempdir.h"
#include "Logger.h"

namespace slxio
{

    SimulinkModel* LoadSystem(const fs::path& path)
    {
        if (path.empty() || !fs::exists(path))
        {
            Logger::Info("file do not exists");
            return nullptr;
        }
        // create a temporary directory to extract the archive
        ConfigOption config;
        // use CleanupOption::Never option for debug only, by default
        // you will find a slxio_***** directory in your local system tempory directory
        // in normal mode it gonn be deleted after function return
        config.m_cleanup = CleanupOption::Always;
        config.m_prefix = "slxio_temp";
        Tempdir tempdir(config);
        fs::path tempdirpath = tempdir.GetDirPath();
        Archive archive(path);
        archive.SetArchiveExtractDirectory(tempdirpath);
        RETURN_IF_ERROR(archive.Extract(), nullptr);

        SimulinkFileLoader loader;
        ErrorCode ec = ErrorCode::Ok;
        SimulinkFile sf = loader.Load(tempdirpath, ec);
        RETURN_IF_ERROR(ec, nullptr);

        // get the file extension , check if it is slx or mdl
        // if it is mdl and SLXIO_MDL is OFF an error will be triggered
        std::string ext = path.extension().string();
        if (ext == ".slx")
        {
            SimulinkModelSLXBuilder mdlbuilder;
            BuildObject buildobj = mdlbuilder.Build(sf.m_blockdiagram);
            auto output = buildobj.m_output;
            // convert the std::shared_ptr<IObject> to SimulinkModel*
            return dynamic_cast<SimulinkModel*>(output.get());
        }
        if (ext == ".mdl")
        {
#if SLXIO_MDL
            SimulinkModelMDLBuilder mdlbuilder;
            BuildObject buildobj = mdlbuilder.Build(sf.m_blockdiagram);
            auto output = buildobj.m_output;
            return dynamic_cast<SimulinkModel*>(output.get());
#else
            throw std::runtime_error("MDL file support is not enabled.");
#endif
        }

        return nullptr;
    }

}; // namespace slxio
