
Y_CreateTest(ink
format
)

Y_LinkLibraries(test-ink y-ink y png_static y-jpeg tiff)

if(WIN32)
    target_link_libraries(test-ink zlibstatic)
endif()

enable_testing()

Y_UTEST(broker)
Y_UTEST(bitmap)
Y_UTEST(pixmap)
Y_UTEST(hist)
Y_UTEST(filter)
Y_UTEST(3x3)

Y_UTEST(format:bmp)
Y_UTEST(format:png)
Y_UTEST(format:jpg)
Y_UTEST(format:tiff)

Y_UTEST(edges)
