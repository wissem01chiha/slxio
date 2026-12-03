# Copyright 2025-2026 Wissem Chiha
#
# Licensed under the Apache License, Version 2.0 (the "License");

add_internal_module(IOImportMDL)
module_link_libraries(IOImportMDL CommonCore IOCommon IOImportCommon)
add_subdirectory(Tests)
