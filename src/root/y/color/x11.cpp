
#include "y/color/x11.hpp"

namespace Yttrium
{
    namespace Color
    {
        const X11  X11::Table[] =
        {
#include "x11/incl.hxx"
        };

        const size_t X11 :: Count = sizeof(Table)/sizeof(Table[0]);

        RGBA<uint8_t> X11:: Get(Random::CoinFlip &ran) noexcept
        {
            const size_t i = 1+ran.toss<size_t>(Count-2); assert(i>0); assert(i<Count);
            const X11  & c = Table[i];
            return RGBA<uint8_t>(c.r,c.g,c.b);
        }
    }
}

