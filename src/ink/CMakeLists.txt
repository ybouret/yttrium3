include_directories(. ../root )

set(Y_TIFF_RPATH "../y/tiff/libtiff")
include_directories("${CMAKE_CURRENT_BINARY_DIR}/${Y_TIFF_RPATH}")
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/${Y_TIFF_RPATH}")


Y_CreateLibrary(y-ink
y/ink
y/ink/histogram
y/ink/image
y/ink/image/format
y/ink/image/format/pnm
y/ink/ops
y/ink/broker
)

add_subdirectory(tests)
Y_Regression(ink)
