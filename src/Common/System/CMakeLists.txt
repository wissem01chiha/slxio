# Copyright 2025-2026 Wissem Chiha
#
# Licensed under the Apache License, Version 2.0 (the "License");

add_module(System)
module_link_libraries(System Core Archive pugixml)
module_include_directories(System ${PROJECT_EXTERN_SOURCE_DIR}/pugixml)
add_subdirectory(Tests)
