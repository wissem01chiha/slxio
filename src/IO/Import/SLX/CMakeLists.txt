# Copyright 2025-2026 Wissem Chiha
#
# Licensed under the Apache License, Version 2.0 (the "License");

add_internal_module(IOImportSLX)
module_link_libraries(
  IOImportSLX
  CommonCore
  IOCommon
  IOImportCommon
  pugixml
  SimulinkConfiguration
  SimulinkCore
  SimulinkMisc
  SimulinkStateflow)
add_subdirectory(Tests)
