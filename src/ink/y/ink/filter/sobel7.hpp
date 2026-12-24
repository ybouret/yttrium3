


//! \file

#ifndef Y_Ink_Sobel7_Included
#define Y_Ink_Sobel7_Included 1

#include "y/config/setup.hpp"

namespace Yttrium
{
    namespace Ink
    {
        //! Sobel 7x7 filter
        struct Sobel7
        {
            static const short int    Coeff[]; //!< coefficients
            static const size_t       Count;   //!< 49
        };
    }

}

#endif // !Y_Ink_Sobel7_Included

