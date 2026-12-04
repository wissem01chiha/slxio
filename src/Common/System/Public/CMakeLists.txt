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

add_internal_module(
  System
  Tempdir.cpp
  SimulinkFileLoader.cpp
  SimulinkFileWriter.cpp
  Filesystem.cpp
  SimulinkFile.cpp
  SimulinkFileInfo.cpp)
module_link_libraries(System CommonCore CommonArchive pugixml)
if(SIMULINK_COMPATIBILTY_2024)
  module_link_libraries(System yyjson)
endif()
target_include_directories(
  System
  PUBLIC ${PROJECT_EXTERN_SOURCE_DIR}/doctest
         ${PROJECT_EXTERN_SOURCE_DIR}/pugixml
         ${PROJECT_EXTERN_SOURCE_DIR}/yyjson)
