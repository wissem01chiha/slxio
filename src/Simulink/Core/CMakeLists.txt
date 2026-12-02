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

add_module(
  SimulinkCore
  SimulinkDataType.cpp
  SimulinkSignal.cpp
  SimulinkParameterInfo.cpp
  SimulinkParameter.cpp
  SimulinkBlockType.cpp
  SimulinkModelType.cpp
  SimulinkInPort.cpp
  SimulinkOutPort.cpp
  SimulinkPortType.cpp
  SimulinkBlockCategory.cpp
  SimulinkPortBase.cpp
  SimulinkBlock.cpp
  SimulinkElement.cpp
  SimulinkElementBase.cpp
  SimulinkModel.cpp
  ParameterizedElement.cpp
  SimulinkObject.cpp
  SimulinkArray.cpp
  SimulinkLine.cpp
  SimulinkModelInfo.cpp)
module_link_libraries(SimulinkCore Core SimulinkMisc SimulinkConfiguration
                      SimulinkAnnotation SimulinkStateflow)

add_subdirectory(Tests)
