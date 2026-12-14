//! \file

#ifndef Y_Information_ByteShuffle_Included
#define Y_Information_ByteShuffle_Included 1

#include "y/hide.hpp"
#include "y/container/writable.hpp"

namespace Yttrium
{
    namespace Information
    {
        struct ByteShuffle
        {
            template <typename T>     static inline
            void Encode(Writable<uint8_t> &target, const Readable<T> &source)
            {
                const size_t WordSize = sizeof(T);
                assert(target.size() == WordSize * source.size() );
                const size_t dims = source.size();
                size_t       indx = 0;
                for(size_t j=0;j<WordSize;++j)
                    for(size_t i=1;i<=dims;++i)
                        target[++indx] = *(Hide::Cast<uint8_t>(&source[i])+j);

            }


            template <typename T> static inline
            void Decode(Writable<T> &target, const Readable<uint8_t> &source)
            {
                const size_t WordSize = sizeof(T);
                assert(source.size() == WordSize * target.size() );
                const size_t dims = target.size();
                size_t       indx = 0;
                for(size_t j=0;j<WordSize;++j)
                    for(size_t i=1;i<=dims;++i)
                        *(Hide::Cast<uint8_t>(&target[i])+j) = source[++indx];
                
            }

        };
    }

}


#endif // !Y_Information_ByteShuffle_Included

