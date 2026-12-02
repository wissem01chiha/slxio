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

add_internal_tests(
  SimulinkConfiguration
  TestSimulinkCodeGeneration.cpp
  TestSimulinkConfigSet.cpp
  TestSimulinkConfigSetCollection.cpp
  TestSimulinkConfigSetComponent.cpp
  TestSimulinkCoverage.cpp
  TestSimulinkDebugging.cpp
  TestSimulinkHardware.cpp
  TestSimulinkModelReference.cpp
  TestSimulinkOptimization.cpp
  TestSimulinkRtw.cpp
  TestSimulinkSfsim.cpp
  TestSimulinkSolver.cpp)
