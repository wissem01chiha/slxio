# expect variable DIR
file(GLOB CLEANDIRS "${DIR}/sandbox-*.d[0-9]*")
if(CLEANDIRS)
  message(STATUS "Removing ${CLEANDIRS}")
  file(REMOVE_RECURSE ${CLEANDIRS})
endif()
