

//! \file

#ifndef Y_Ink_Sobel5_Included
#define Y_Ink_Sobel5_Included 1

#include "y/config/setup.hpp"

namespace Yttrium
{
    namespace Ink
    {

        struct Sobel5
        {
            static const char * const Name;
            static const short int    Coeff[];
            static const size_t       Count;
        };
    }

}

#endif // !Y_Ink_Sobel5_Included

