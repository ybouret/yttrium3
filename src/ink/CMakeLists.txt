include_directories(. ../root )

# includes for TIFF
set(Y_TIFF_RPATH "../y/tiff/libtiff")
include_directories("${CMAKE_CURRENT_BINARY_DIR}/${Y_TIFF_RPATH}")
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/${Y_TIFF_RPATH}")

#includes for PNG/JPG
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/../")
include_directories("${CMAKE_CURRENT_BINARY_DIR}/../y/png")
include_directories("${CMAKE_CURRENT_BINARY_DIR}/../y/jpeg")

Y_CreateLibrary(y-ink
y/ink
y/ink/histogram
y/ink/image
y/ink/image/format
y/ink/image/format/pnm
y/ink/ops
y/ink/broker
y/ink/filter
y/ink/3x3
y/ink/edges
)

add_subdirectory(tests)
Y_Regression(ink)
