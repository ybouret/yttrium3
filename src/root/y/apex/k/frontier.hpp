//! \file

#ifndef Y_Apex_Frontier_Included
#define Y_Apex_Frontier_Included 1

#include "y/config/setup.hpp"

namespace Yttrium
{
    namespace Apex
    {

        //! default bytes to switch from long to dft multiplication
#define Y_Apex_Frontier_MulBytes 512

        //! default bytes to switch from long to dft square
#define Y_Apex_Frontier_SqrBytes 512

        //! name parameters to choose multiplication method
        struct Frontier
        {
            static size_t MulBytes; //!< switch bytes to change method
            static size_t SqrBytes; //!< switch bytes to change method
        };

    }
}

#endif // !Y_Apex_Frontier_Included


