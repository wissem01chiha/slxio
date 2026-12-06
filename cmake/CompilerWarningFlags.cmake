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

set(_compiler_warning_flags "")

if(MSVC)
  list(APPEND _compiler_warning_flags /W3)
  list(APPEND _compiler_warning_flags /wd4005)
endif()

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang|AppleClang"
   OR CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
  list(APPEND _compiler_warning_flags -Wno-macro-redefined)
endif()

add_compile_options(${_compiler_warning_flags})