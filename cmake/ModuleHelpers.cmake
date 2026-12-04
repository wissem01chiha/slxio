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

function(add_internal_module module_name)
  set(sources "")
  if(NOT ARGN)
    _internal_module_sources(sources)
  else()
    set(sources ${ARGN})
  endif()
  set(_compilable ${sources})
  list(FILTER _compilable INCLUDE REGEX "\\.cpp$")
  if(NOT _compilable)
    add_library(${module_name} INTERFACE)
    add_library(SLXIO::${module_name} ALIAS ${module_name})
    target_include_directories(
      ${module_name}
      INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>
                $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
                $<INSTALL_INTERFACE:${SLXIO_INSTALL_INCLUDEDIR}>)
    return()
  endif()
  if(SLXIO_SHARED_LIBS)
    add_library(${module_name} SHARED ${sources})
    add_library(SLXIO::${module_name} ALIAS ${module_name})
  endif()
  if(SLXIO_STATIC_LIBS)
    add_library(${module_name} STATIC ${sources})
    add_library(SLXIO::${module_name} ALIAS ${module_name})
  endif()
  if(SLXIO_SHARED_AND_STATIC_LIBS)
    add_library(${module_name}_s STATIC ${sources})
    add_library(SLXIO::${module_name}_s ALIAS ${module_name}_s)
    add_library(${module_name} SHARED ${sources})
    add_library(SLXIO::${module_name} ALIAS ${module_name})
  endif()

  target_include_directories(
    ${module_name}
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>
           $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
           $<INSTALL_INTERFACE:${SLXIO_INSTALL_INCLUDEDIR}>
    PRIVATE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Private>)

  if(SLXIO_SHARED_AND_STATIC_LIBS)
    target_include_directories(
      ${module_name}_s
      PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>
             $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
             $<INSTALL_INTERFACE:${SLXIO_INSTALL_INCLUDEDIR}>
      PRIVATE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Private>)
  endif()
  _internal_module_install(${module_name} ${_compilable})
endfunction()

function(module_link_libraries module_name)
  if(TARGET ${module_name})
    get_target_property(_type ${module_name} TYPE)
    if(_type STREQUAL "INTERFACE_LIBRARY")
      target_link_libraries(${module_name} INTERFACE ${ARGN})
      return()
    endif()
  endif()
  if(SLXIO_SHARED_AND_STATIC_LIBS
     AND TARGET ${module_name}_s
     AND TARGET ${module_name})
    target_link_libraries(${module_name}_s PUBLIC ${ARGN})
    target_link_libraries(${module_name} PUBLIC ${ARGN})
  endif()
  if(SLXIO_SHARED_LIBS AND TARGET ${module_name}_s)
    target_link_libraries(${module_name}_s PUBLIC ${ARGN})
  endif()
  if(SLXIO_STATIC_LIBS)
    target_link_libraries(${module_name} PUBLIC ${ARGN})
  endif()
endfunction()

function(_internal_module_sources sources)
  file(GLOB _public_sources CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.cpp")
  file(GLOB _public_headers CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.h")
  file(GLOB _private_sources CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cpp")
  file(GLOB _private_headers CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.h")
  set(_sources ${_public_sources} ${_public_headers} ${_private_sources}
               ${_private_headers})
  set(${sources}
      ${_sources}
      PARENT_SCOPE)
endfunction()

function(_internal_module_install module_name is_compilable)
  set(SLXIO_INSTALL_INCLUDEDIR "${CMAKE_INSTALL_INCLUDEDIR}/slxio")
  if(NOT ${is_compilable})
      install(TARGETS ${module_name})
      install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/Public/
          DESTINATION ${SLXIO_INSTALL_INCLUDEDIR}
          FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp")
    return()
  endif()
  if(SLXIO_STATIC_LIBS OR SLXIO_SHARED_LIBS)
    install(TARGETS ${module_name}
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            INCLUDES DESTINATION ${SLXIO_INSTALL_INCLUDEDIR})
  endif()
  if(SLXIO_SHARED_AND_STATIC_LIBS)
    install(TARGETS ${module_name}_s
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
            INCLUDES DESTINATION ${SLXIO_INSTALL_INCLUDEDIR})
    install(TARGETS ${module_name}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            INCLUDES DESTINATION ${SLXIO_INSTALL_INCLUDEDIR})
  endif()
  install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/Public/
          DESTINATION ${SLXIO_INSTALL_INCLUDEDIR}
          FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp")
endfunction()