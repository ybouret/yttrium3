


#include "y/ink/filter/sobel7.hpp"

namespace Yttrium
{
    namespace Ink
    {

        const short int Sobel7:: Coeff[] =
        {
            -780, -1080, -1404, -1080, -1404, -1080, -780,
            -720, -1170, -1872, -2340, -1872, -1170, -720,
            -468,  -936, -2340, -4680, -2340,  -936, -468,
            0,0,0,0,0,0,0,
            468,  936, 2340, 4680, 2340,  936, 468,
            720, 1170, 1872, 2340, 1872, 1170, 720,
            780, 1080, 1404, 1080, 1404, 1080, 780
        };

        const size_t Sobel7:: Count = sizeof(Coeff)/sizeof(Coeff[0]);
    }

}
