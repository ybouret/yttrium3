
#include "y/ink/filter/sobel3.hpp"

namespace Yttrium
{
    namespace Ink
    {



        const char * const Sobel3:: Name = "Sobel3";


        const int Sobel3:: Coeff[] =
        {
            -1,-1,-1,
            0,0,0,
            1,1,1
        };

        const size_t Sobel3:: Count = sizeof(Coeff)/sizeof(Coeff[0]);
    }

}
