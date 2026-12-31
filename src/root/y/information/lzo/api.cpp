
#include "y/information/lzo/api.hpp"
#include "y/lzo/minilzo.h"
#include "y/exception.hpp"

namespace Yttrium
{
    namespace Information
    {

        const char * const LZO:: CallSign = "LZO";
        
        LZO:: ~LZO() noexcept
        {
        }

        LZO:: LZO()
        {
            if (lzo_init() != LZO_E_OK)
            {
                //printf("internal error - lzo_init() failed !!!\n");
                //printf("(this usually indicates a compiler bug - try recompiling\nwithout optimizations, and enable '-DLZO_DEBUG' for diagnostics)\n");
                throw Specific::Exception(CallSign, "probable compiler bug...");
            }
        }


#if 0
        size_t LZO:: workSize(const size_t IN_LEN)
        {
            return IN_LEN + IN_LEN / 16 + 64 + 3;
        }
#endif

    }

}

