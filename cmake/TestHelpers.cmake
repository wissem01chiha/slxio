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

include(3rdparty/doctest)

function(add_internal_tests library_name)
if(SLXIO_TESTS)
  enable_testing()
  foreach(test_source IN LISTS ARGN)
    get_filename_component(test_source_name "${test_source}" NAME_WE)
    add_executable(${test_source_name} ${test_source})
    target_link_libraries(${test_source_name} PRIVATE ${library_name})
    target_include_directories(
      ${test_source_name}
      PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../Private)
    add_dependencies(${test_source_name} ${library_name})
    doctest_discover_tests(${test_source_name} WORKING_DIRECTORY
                           ${CMAKE_CURRENT_BINARY_DIR} PROPERTIES LABELS "unit")
  endforeach()
endif()
endfunction()

function(add_internal_tests_data)
if(SLXIO_TESTS)
  foreach(test_data_source IN LISTS ARGN)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${test_data_source}")
      file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/${test_data_source}"
           DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")
    endif()
  endforeach()
endif()
endfunction()
