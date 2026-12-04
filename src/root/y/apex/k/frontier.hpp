//! \file

#ifndef Y_Apex_Frontier_Included
#define Y_Apex_Frontier_Included 1

#include "y/config/setup.hpp"

namespace Yttrium
{
    namespace Apex
    {

#define Y_Apex_Frontier_BytesForDFT 2000

#if !defined(Y_Apex_Frontier_BytesForDFT)
#error "Missing Y_Apex_Frontier_BytesForDFT"
#endif


        struct Frontier
        {
            static size_t BytesForDFT; 
        };

    }
}

#endif // !Y_Apex_Frontier_Included


