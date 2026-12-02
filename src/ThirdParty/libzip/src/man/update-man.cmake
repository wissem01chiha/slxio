# expect variables IN and OUT
execute_process(COMMAND mandoc -T man ${IN} OUTPUT_VARIABLE MAN)
string(REGEX REPLACE "(NetBSD|macOS) [0-9.]*" "NiH" MAN "${MAN}")
file(WRITE ${OUT}.new "${MAN}")
configure_file(${OUT}.new ${OUT} COPYONLY)
file(REMOVE ${OUT}.new)
