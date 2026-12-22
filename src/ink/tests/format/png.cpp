
#include "y/ink/image/formats.hpp"
#include "y/core/rand.hpp"
#include "y/utest/run.hpp"
#include "y/color/x11.hpp"

using namespace Yttrium;

Y_UTEST(format_png)
{
    Core::Rand          ran;
    Ink::Formats      & fdb = Ink::Formats::Std();
    Ink::Image          img( ran.in<size_t>(100,200), ran.in<size_t>(100,200) );

    const String fileName = "img.png";
    Ink::Options options;
    options["level"] = "9";

    for(size_t i=img.n/2;i>0;--i)
    {
        img( ran.in<unit_t>(0,img.yt) )( ran.in<unit_t>(0,img.xt) ) = Color::X11::Get(ran);
    }

    Ink::Image tmp = fdb.saveAndReload(img,fileName,&options);
    Y_CHECK(tmp==img);

}
Y_UDONE()


