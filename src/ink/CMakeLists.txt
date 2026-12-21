include_directories(. ../root)

Y_CreateLibrary(y-ink
y/ink
y/ink/histogram
y/ink/image
y/ink/ops
y/ink/broker
)

add_subdirectory(tests)
Y_Regression(ink)
