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

set(RELEASE_YEARS
    2019
    2020
    2021
    2022
    2023
    2024
    2025)

file(TO_CMAKE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/data" SLXIO_TEST_DATA_DIR)
foreach(_year IN LISTS RELEASE_YEARS)
  if(SIMULINK_${_year})
    set(_release "R${_year}")
    set(regress_test_sources)
    add_subdirectory("src/${_release}")
    if(regress_test_sources)
      foreach(_test_source IN LISTS regress_test_sources)
        get_filename_component(_test_name "${_test_source}" NAME_WE)
        set(_test_target "${_test_name}_${_release}")
        add_executable(${_test_target} "${_test_source}")
        target_link_libraries(${_test_target} PRIVATE SLXIO::SLXIO
                                                      doctest::doctest)
        target_include_directories(
          ${_test_target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/shared")
        target_compile_definitions(
          ${_test_target}
          PRIVATE "SLXIO_TEST_DATA_DIR=\"${SLXIO_TEST_DATA_DIR}\"")
        doctest_discover_tests(
          ${_test_target}
          TEST_PREFIX
          "${_release}_"
          WORKING_DIRECTORY
          "${CMAKE_CURRENT_BINARY_DIR}"
          PROPERTIES
          LABELS
          "regression;${_release}")
      endforeach()
    endif()
  endif()
endforeach()