
#include "y/utest/driver.hpp"

Y_UTEST_DECL(8)
{
    Y_UTEST(broker);
    Y_UTEST(bitmap);
    Y_UTEST(pixmap);
    Y_UTEST(hist);
    Y_UTEST(filter);
    Y_UTEST(3x3);

    Y_UTEST(format_bmp);
    Y_UTEST(format_png);
    Y_UTEST(format_jpg);
    Y_UTEST(format_tiff);
    
    Y_UTEST(edges);
}
Y_UTEST_EXEC()
