#include "y/ink/image/formats.hpp"
#include "y/core/rand.hpp"
#include "y/utest/run.hpp"
#include "y/color/x11.hpp"

namespace Yttrium
{
    namespace Ink
    {

    }
}

using namespace Yttrium;

Y_UTEST(edges)
{

    Ink::Formats & fdb = Ink::Formats::Std();
    if(argc>1)
    {
        const String     imgName = argv[1];
        const Ink::Image img     = fdb.load(imgName,0);
    }


}
Y_UDONE()


