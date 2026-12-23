
#include "y/ink/filter/sobel3.hpp"

namespace Yttrium
{
    namespace Ink
    {


        const short int Sobel3:: Coeff[] =
        {
            -1,-2,-1,
            0,0,0,
            1,2,1
        };

        const size_t Sobel3:: Count = sizeof(Coeff)/sizeof(Coeff[0]);
    }

}
