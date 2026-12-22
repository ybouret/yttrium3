
Y_CreateTest(ink
format
)

Y_LinkLibraries(test-ink y-ink y)

enable_testing()

Y_UTEST(broker)
Y_UTEST(bitmap)
Y_UTEST(pixmap)
Y_UTEST(hist)

Y_UTEST(format:bmp)

