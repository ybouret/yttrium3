

//! \file

#ifndef Y_Ink_Sobel5_Included
#define Y_Ink_Sobel5_Included 1

#include "y/config/setup.hpp"

namespace Yttrium
{
    namespace Ink
    {

        //! Sobel 5x5 filter
        struct Sobel5
        {
            static const short int    Coeff[]; //!< coefficients
            static const size_t       Count;   //!< 25
        };
    }

}

#endif // !Y_Ink_Sobel5_Included

