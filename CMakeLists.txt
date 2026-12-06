# Copyright 2025-2026 Wissem Chiha
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#   http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

cmake_minimum_required(VERSION 3.18...3.21 FATAL_ERROR)

project(SLXIO)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_BUILD_PARALLEL_LEVEL 8)

find_package(Threads REQUIRED)

list(PREPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

include(Version)

set(PROJECT_DESCRIPTION "SIMULINK SLX File I/O Library")
set(PROJECT_HOMEPAGE_URL "https://github.com/wissem01chiha/slxio")
set(CMAKE_PROJECT_SPDX_LICENSE "Apache-2.0")

get_property(IS_MULTI GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT IS_MULTI AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

include(LTO)
include(CTest)
include(Options)
include(ModuleHelpers)
include(BuildHelpers)
include(TestHelpers)
include(CompilerFlags)
include(CompilerPlatformFlags)
include(CompilerWarningFlags)

if(SLXIO_OPENMP)
  find_package(OpenMP REQUIRED COMPONENTS CXX)
endif()

enable_testing()

if(SLXIO_PIC)
  set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

if(APPLE)
  include(Apple)
endif()

if(MINGW)
  include(MinGW)
endif()

add_subdirectory(src)

if(SLXIO_TESTS)
    add_subdirectory(test)
endif()

if(SLXIO_EXAMPLES)
  add_subdirectory(examples)
endif()

if(SLXIO_DOXYGEN)
  add_subdirectory(docs)
endif()

include(Install)
include(DEB)