# Copyright 2025-2026 Wissem Chiha
#
# Licensed under the Apache License, Version 2.0 (the "License"); you may not
# use this file except in compliance with the License. You may obtain a copy of
# the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
# WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the
# License for the specific language governing permissions and limitations under
# the License.

add_subdirectory(ThirdParty)
add_subdirectory(Common)
add_subdirectory(Math)
add_subdirectory(Simulink)
add_subdirectory(IO)
add_subdirectory(Public)
if(SLXIO_PYTHON)
  add_subdirectory(Python)
endif()
if(SLXIO_PROGRAMS)
  add_subdirectory(Programs)
endif()
if(SLXIO_QT)
  add_subdirectory(GUISupport)
endif()

add_library(SLXIO INTERFACE)
add_library(SLXIO::SLXIO ALIAS SLXIO)
target_include_directories(
  SLXIO
  INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/slxio>)
target_link_libraries(
  SLXIO
  INTERFACE SimulinkCore
            SimulinkConfiguration
            SimulinkMisc
            SimulinkStateflow
            SimulinkData
            SimulinkAnnotation
            SimulinkLayout
            Public 
            CommonCore
            CommonColor
            MathCommon
            CommonArchive
            ImportCommon
            CommonSystem)
if(SLXIO_MDL)
  target_link_libraries(SLXIO INTERFACE IOExportMDL IOImportMDL)
endif()
