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

set(_compiler_flags "")
set(_link_options "")

if(SLXIO_WERROR)
  list(APPEND _compiler_flags -Werror)
endif()
if(MSVC)
  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    list(APPEND _compiler_flags /Od /Zi /MDd /EHsc)
  elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    list(APPEND _compiler_flags /O2 /MD /EHsc)
  endif()
  if(SLXIO_ASAN)
    list(APPEND _compiler_flags /fsanitize=address)
    list(APPEND _link_options /fsanitize=address)
  endif()
  if(SLXIO_UBSAN)
    message(FATAL_ERROR "UBsan not supported with MSVC compiler")
  endif()
  if(SLXIO_MSAN)
    message(FATAL_ERROR "MSan not supported with MSVC compiler")
  endif()
  if(SLXIO_TSAN)
    message(FATAL_ERROR "TSan not supported with MSVC compiler")
  endif()
endif()
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    list(APPEND _compiler_flags -O0 -g -DDEBUG)
  elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    list(APPEND _compiler_flags -O3)
  endif()
  if(SLXIO_COVERAGE)
    list(APPEND _compiler_flags --coverage)
    list(APPEND _link_options --coverage)
  endif()
  if(SLXIO_ASAN)
    list(APPEND _compiler_flags -fsanitize=address -fno-omit-frame-pointer)
    list(APPEND _link_options -fsanitize=address -fno-omit-frame-pointer)
  endif()
  if(SLXIO_UBSAN)
    list(APPEND _compiler_flags -fsanitize=undefined)
    list(APPEND _link_options -fsanitize=undefined)
  endif()
  if(SLXIO_MSAN AND NOT SLXIO_ASAN AND NOT SLXIO_UBSAN AND NOT SLXIO_TSAN)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang")
      list(APPEND _compiler_flags -fsanitize=memory)
      list(APPEND _link_options -fsanitize=memory -stdlib=libc++)
      add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-stdlib=libc++>)
      # https://clang.llvm.org/docs/MemorySanitizer.html#origin-tracking
      set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}  -fsanitize-memory-track-origins=2")
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
      message(FATAL_ERROR "MemorySanitizer requires Clang; GCC does not support -fsanitize=memory")
    endif()
  endif()
  if(SLXIO_TSAN AND NOT SLXIO_ASAN AND NOT SLXIO_UBSAN AND NOT SLXIO_MSAN)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang")
      list(APPEND _compiler_flags -fsanitize=thread)
      list(APPEND _link_options -fsanitize=thread -stdlib=libc++)
      add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-stdlib=libc++>)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
      list(APPEND _compiler_flags -fsanitize=thread)
      list(APPEND _link_options -fsanitize=thread)
    endif()
  endif()
endif()

add_compile_options(${_compiler_flags})
add_link_options(${_link_options})
