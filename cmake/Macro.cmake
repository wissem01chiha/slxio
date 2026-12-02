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

include(CMakeDependentOption)

macro(advanced_option option_name description value)
  option(${option_name} "${description}" ${value})
  mark_as_advanced(${option_name})
endmacro()

macro(configure_option option_name description value)
  option(${option_name} "${description}" ${value})
  if(${option_name})
    set(${option_name} 1)
  else()
    set(${option_name} 0)
  endif()
endmacro()

macro(advanced_dependent_option option_name description value dependent_option
      dependent_value)
  cmake_dependent_option(${option_name} "${description}" ${value}
                         "${dependent_option}" ${dependent_value})
  mark_as_advanced(${option_name})
endmacro()

macro(advanced_configure_option option_name description value)
  option(${option_name} "${description}" ${value})
  mark_as_advanced(${option_name})
  if(${option_name})
    set(${option_name} 1)
  else()
    set(${option_name} 0)
  endif()
endmacro()

# SLXIO_SHARED_AND_STATIC_LIBS : ${module_name} shared, ${module_name}_s static
# SLXIO_SHARED_LIBS : ${module_name} shared SLXIO_STATIC_LIBS : ${module_name}
# static
macro(_slxio_derive_module_target module_name output_var)
  set(_slxio_src_root "${CMAKE_SOURCE_DIR}/src")
  file(RELATIVE_PATH _slxio_module_relative "${_slxio_src_root}"
       "${CMAKE_CURRENT_SOURCE_DIR}")
  if(_slxio_module_relative MATCHES "^\.\./|^ThirdParty/|^$")
    set(${output_var} "${module_name}")
  else()
    string(REPLACE "/" "" _slxio_module_target "${_slxio_module_relative}")
    set(${output_var} "${_slxio_module_target}")
  endif()
endmacro()

macro(_slxio_module_targets module_name output_var)
  _slxio_derive_module_target("${module_name}" _slxio_module_target)
  set(${output_var} "${_slxio_module_target}")
  if(SLXIO_SHARED_AND_STATIC_LIBS)
    list(APPEND ${output_var} "${_slxio_module_target}_s")
  endif()
endmacro()

macro(add_internal_module module_name)
  add_module(${module_name} ${ARGN})
endmacro()

macro(add_module module_name)
  _slxio_derive_module_target("${module_name}" _slxio_module_target)

  file(GLOB _slxio_public_sources CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.cpp")
  file(GLOB _slxio_public_headers CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.h")
  file(GLOB _slxio_private_sources CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cpp")
  file(GLOB _slxio_private_headers CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.h")

  set(_slxio_explicit_sources)
  foreach(_slxio_source IN LISTS ARGN)
    if(IS_ABSOLUTE "${_slxio_source}")
      list(APPEND _slxio_explicit_sources "${_slxio_source}")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Public/${_slxio_source}")
      list(APPEND _slxio_explicit_sources
           "${CMAKE_CURRENT_SOURCE_DIR}/Public/${_slxio_source}")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Private/${_slxio_source}")
      list(APPEND _slxio_explicit_sources
           "${CMAKE_CURRENT_SOURCE_DIR}/Private/${_slxio_source}")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${_slxio_source}")
      list(APPEND _slxio_explicit_sources
           "${CMAKE_CURRENT_SOURCE_DIR}/${_slxio_source}")
    else()
      list(APPEND _slxio_explicit_sources "${_slxio_source}")
    endif()
  endforeach()

  set(_slxio_sources
      ${_slxio_public_sources}
      ${_slxio_public_headers}
      ${_slxio_private_sources}
      ${_slxio_private_headers}
      ${_slxio_explicit_sources})
  list(REMOVE_DUPLICATES _slxio_sources)

  set(_slxio_has_cpp_sources FALSE)
  foreach(_slxio_source IN LISTS _slxio_sources)
    if(_slxio_source MATCHES "\\.(cpp|cc|cxx)$")
      set(_slxio_has_cpp_sources TRUE)
    endif()
  endforeach()

  if(NOT _slxio_has_cpp_sources)
    add_library(${_slxio_module_target} INTERFACE)
  elseif(SLXIO_SHARED_AND_STATIC_LIBS)
    add_library(${_slxio_module_target}_s STATIC ${_slxio_sources})
    add_library(${_slxio_module_target} SHARED ${_slxio_sources})
    set_target_properties(
      ${_slxio_module_target} PROPERTIES OUTPUT_NAME "${_slxio_module_target}"
                                PREFIX "${CMAKE_SHARED_LIBRARY_PREFIX}")
    set_target_properties(
      ${_slxio_module_target}_s PROPERTIES OUTPUT_NAME "${_slxio_module_target}_s"
                                  PREFIX "${CMAKE_STATIC_LIBRARY_PREFIX}")
  elseif(SLXIO_SHARED_LIBS)
    add_library(${_slxio_module_target} SHARED ${_slxio_sources})
    set_target_properties(
      ${_slxio_module_target} PROPERTIES OUTPUT_NAME "${_slxio_module_target}"
                                PREFIX "${CMAKE_SHARED_LIBRARY_PREFIX}")
  elseif(SLXIO_STATIC_LIBS)
    add_library(${_slxio_module_target} STATIC ${_slxio_sources})
    set_target_properties(
      ${_slxio_module_target} PROPERTIES OUTPUT_NAME "${_slxio_module_target}"
                                  PREFIX "${CMAKE_STATIC_LIBRARY_PREFIX}")
  endif()

  if(NOT "${module_name}" STREQUAL "${_slxio_module_target}")
    add_library(${module_name} ALIAS ${_slxio_module_target})
  endif()

  if(TARGET ${_slxio_module_target})
    if(NOT _slxio_has_cpp_sources)
      target_include_directories(
        ${_slxio_module_target}
        INTERFACE
          $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>
          $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>)
    else()
      target_include_directories(
        ${_slxio_module_target}
        PUBLIC
          $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>
          $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        PRIVATE
          $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Private>)
    endif()
  endif()
  if(SLXIO_SHARED_AND_STATIC_LIBS AND TARGET ${_slxio_module_target}_s)
    target_include_directories(
      ${_slxio_module_target}_s
      PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
      PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Private>)
  endif()
endmacro()

macro(module_link_libraries module_name)
  _slxio_derive_module_target("${module_name}" _slxio_module_target)
  if(TARGET ${_slxio_module_target})
    target_link_libraries(${_slxio_module_target} PUBLIC ${ARGN})
  endif()
  if(SLXIO_SHARED_AND_STATIC_LIBS AND TARGET ${_slxio_module_target}_s)
    target_link_libraries(${_slxio_module_target}_s PUBLIC ${ARGN})
  endif()
endmacro()

macro(module_include_directories module_name)
  _slxio_derive_module_target("${module_name}" _slxio_module_target)
  if(TARGET ${_slxio_module_target})
    target_include_directories(${_slxio_module_target} PUBLIC ${ARGN})
  endif()
  if(SLXIO_SHARED_AND_STATIC_LIBS AND TARGET ${_slxio_module_target}_s)
    target_include_directories(${_slxio_module_target}_s PUBLIC ${ARGN})
  endif()
endmacro()
