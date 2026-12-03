vcpkg_check_linkage(ONLY_STATIC)

get_filename_component(SLXIO_SOURCE_PATH "${CURRENT_PORT_DIR}/.." ABSOLUTE)

vcpkg_cmake_configure(
  SOURCE_PATH "${SLXIO_SOURCE_PATH}"
  OPTIONS
    -DSLXIO_TESTS=OFF
    -DSLXIO_INSTALL_LICENSES=OFF)

vcpkg_cmake_install()
vcpkg_cmake_config_fixup(PACKAGE_NAME slxio CONFIG_PATH lib/cmake/slxio)
vcpkg_copy_pdbs()

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/share")

file(GLOB SLXIO_LICENSE_FILES "${SLXIO_SOURCE_PATH}/LICENSES/*.txt")
vcpkg_install_copyright(
  FILE_LIST "${SLXIO_SOURCE_PATH}/LICENSE.txt" ${SLXIO_LICENSE_FILES})
