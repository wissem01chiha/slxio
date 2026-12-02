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

add_module(
  Core
  StringObject.cpp
  Error.cpp
  Logger.cpp
  Diagnostic.cpp
  Version.cpp
  SimulinkReleaseHelper.cpp)
configure_file(Config.h.in ${CMAKE_CURRENT_BINARY_DIR}/Config.h @ONLY)
module_link_libraries(Core spdlog)
target_precompile_headers(Core PRIVATE Public/CommonPCH.h)
module_include_directories(Core ${PROJECT_EXTERN_SOURCE_DIR}/doctest
                           ${PROJECT_EXTERN_SOURCE_DIR}/spdlog)

add_subdirectory(Tests)
