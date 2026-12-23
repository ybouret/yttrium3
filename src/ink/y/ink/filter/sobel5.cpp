

#include "y/ink/filter/sobel5.hpp"

namespace Yttrium
{
    namespace Ink
    {


        const short int Sobel5:: Coeff[] =
        {
            -5,  -8, -10,  -8, -5,
            -4, -10, -20, -10, -4,
            0,0,0,0,0,
            4,10,20,10,4,
            5,8,10,8,5
        };

        const size_t Sobel5:: Count = sizeof(Coeff)/sizeof(Coeff[0]);
    }

}
