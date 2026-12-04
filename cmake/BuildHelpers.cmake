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

include(CMakeHelpers)

# Change this variable to add a prefix before each compiled CMake static/shared
# targets
function(cmake_library_prefix prefix)
  set(CMAKE_STATIC_LIBRARY_PREFIX ${prefix})
  set(CMAKE_SHARED_LIBRARY_PREFIX ${prefix})
endfunction()

if((SLXIO_SHARED_AND_STATIC_LIBS AND (SLXIO_SHARED_LIBS OR SLXIO_STATIC_LIBS))
   OR (SLXIO_SHARED_LIBS AND SLXIO_STATIC_LIBS)
   OR NOT
      (SLXIO_SHARED_AND_STATIC_LIBS
       OR SLXIO_SHARED_LIBS
       OR SLXIO_STATIC_LIBS))
  message(
    FATAL_ERROR
      "One of SLXIO_SHARED_AND_STATIC_LIBS, SLXIO_SHARED_LIBS, "
      "SLXIO_STATIC_LIBS must be ON. Set the others to OFF.")
endif()
