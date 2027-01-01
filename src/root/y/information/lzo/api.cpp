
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


#include "y/type/destroy.hpp"
#include <iostream>

namespace Yttrium
{
    namespace Information
    {

#define HEAP_ALLOC(var,size) \
lzo_align_t __LZO_MMODEL var [ ((size) + (sizeof(lzo_align_t) - 1)) / sizeof(lzo_align_t) ]

        class LZO:: Codec:: Code : public Object
        {
        public:

            inline explicit Code()   :
            lzo( LZO::Instance() ),
            wrkmem()
            {
                std::cerr << "wrkmem = " << sizeof(wrkmem) << std::endl;
            }
            inline virtual ~Code() noexcept {}

        private:
            Y_Disable_Copy_And_Assign(Code);
            LZO &lzo;
            HEAP_ALLOC(wrkmem, LZO1X_1_MEM_COMPRESS);
        };

        LZO:: Codec:: Codec() : code( new Code() )
        {
            std::cerr << "sizeof(Code)=" << sizeof(Code) << std::endl;
        }


        LZO:: Codec:: ~Codec() noexcept
        {
            assert(code);
            Destroy(code);
        }
    }

}
