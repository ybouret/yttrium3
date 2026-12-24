
//! \file

#ifndef Y_Ink_Sobel3_Included
#define Y_Ink_Sobel3_Included 1

#include "y/config/setup.hpp"

namespace Yttrium
{
    namespace Ink
    {

        //! Sobel 3x3 Filter
        struct Sobel3
        {
            static const short int    Coeff[]; //!< coefficients
            static const size_t       Count;   //!< 9
        };
    }

}

#endif // !Y_Ink_Sobel3_Included

