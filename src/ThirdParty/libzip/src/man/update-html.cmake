# expect variables IN and OUT
execute_process(COMMAND mandoc -T html -Oman=%N.html,style=../nih-man.css ${IN}
                OUTPUT_VARIABLE HTML)
set(LINKBASE "http://pubs.opengroup.org/onlinepubs/9699919799/functions/")
string(REGEX REPLACE "(<a class=\"Xr\" href=\")([^\"]*)(\">)"
                     "\\1${LINKBASE}\\2\\3" HTML "${HTML}")
string(REGEX REPLACE "${LINKBASE}(libzip|zip)" "\\1" HTML "${HTML}")
string(REGEX REPLACE "NetBSD [0-9.]*" "NiH" HTML "${HTML}")
file(WRITE ${OUT}.new "${HTML}")
configure_file(${OUT}.new ${OUT} COPYONLY)
file(REMOVE ${OUT}.new)
