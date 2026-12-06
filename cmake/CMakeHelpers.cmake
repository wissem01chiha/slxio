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

macro(assert)
  if(NOT ${ARGN})
    message(FATAL_ERROR "ASSERT: ${ARGN}.")
  endif()
endmacro()

# a wrapper for cmake_option that marks the option as advanced for cmake gui
macro(advanced_option option_name description value)
  option(${option_name} "${description}" ${value})
  mark_as_advanced(${option_name})
endmacro()

# a wrapper around cmake default option macro, that marks a variable for
# configuration which genertes in .h.in files
macro(configure_option option_name description value)
  option(${option_name} "${description}" ${value})
  if(${option_name})
    set(${option_name} 1)
  else()
    set(${option_name} 0)
  endif()
endmacro()

# a wrapper for cmake_dependent_option that marks the option as advanced for
# cmake gui
macro(advanced_dependent_option option_name description value dependent_option
      dependent_value)
  cmake_dependent_option(${option_name} "${description}" ${value}
                         "${dependent_option}" ${dependent_value})
  mark_as_advanced(${option_name})
endmacro()

# a wrapper around optionthat is marked advanced and serve as configuration 
# in the project
macro(advanced_configure_option option_name description value)
  option(${option_name} "${description}" ${value})
  mark_as_advanced(${option_name})
  if(${option_name})
    set(${option_name} 1)
  else()
    set(${option_name} 0)
  endif()
endmacro()
