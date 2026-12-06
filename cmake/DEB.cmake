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

set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGE_NAME "slxio")
set(CPACK_PACKAGE_VENDOR "Wissem Chiha")
set(CPACK_PACKAGE_CONTACT "chihawissem08@gmail.com")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "SIMULINK SLX and MDL file I/O library")
set(CPACK_PACKAGE_DESCRIPTION "SLXIO provides C++ APIs for reading and writing Simulink model files.")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/wissem01chiha/slxio")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "slxio")
set(CPACK_PACKAGE_FILE_NAME "slxio-${PROJECT_VERSION}-Linux-${CMAKE_SYSTEM_PROCESSOR}")

set(CPACK_DEBIAN_PACKAGE_NAME "libslxio-dev")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Wissem Chiha <chihawissem08@gmail.com>")
set(CPACK_DEBIAN_PACKAGE_SECTION "libs")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libc6-dev")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS OFF)
set(CPACK_DEBIAN_COMPRESSION_TYPE "xz")
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)

set(CPACK_RESOURCE_FILE_LICENSE "${PROJECT_SOURCE_DIR}/LICENSE.txt")
set(CPACK_RESOURCE_FILE_README "${PROJECT_SOURCE_DIR}/README.md")

include(CPack)
