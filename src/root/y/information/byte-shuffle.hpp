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

            //! Default Shuffle Encoding
            template <typename T> static inline
            void Encode(Writable<uint8_t>      &bytes,
                        const Readable<T>      &block)
            {
                const size_t WordSize = sizeof(T);
                assert( block.size() * WordSize == bytes.size() );

                size_t       indx = 0;
                const size_t dims = block.size();
                for(size_t j=0;j<WordSize;++j)
                {
                    for(size_t i=dims;i>0;--i)
                        bytes[++indx] = *(Hide::Cast<uint8_t>( &block[i] ) + j);
                }

            }

            //! Default Shuffle Decoding
            template <typename T> static inline
            void Decode(Writable<T>             &block,
                        const Readable<uint8_t> &bytes)
            {
                const size_t WordSize = sizeof(T);;
                assert( block.size() * WordSize == bytes.size() );


                size_t       indx = 0;
                const size_t dims = block.size();
                for(size_t j=0;j<WordSize;++j)
                {
                    for(size_t i=dims;i>0;--i)
                        *(Hide::Cast<uint8_t>( &block[i] ) + j) = bytes[++indx];
                }

            }



            //__________________________________________________________________
            //
            //
            //! Advanced Shuffle with permutation
            //
            //__________________________________________________________________
            template <typename T> static inline
            void Encode(Writable<uint8_t>      &bytes,
                        const Readable<T>      &block,
                        const Readable<size_t> &sched)
            {
                const size_t WordSize = sizeof(T); assert( sched.size() == WordSize );
                assert( block.size() * WordSize == bytes.size() );


                size_t       indx = 0;
                const size_t dims = block.size();
                for(size_t j=1;j<=WordSize;++j)
                {
                    assert(sched[j]>=1);
                    assert(sched[j]<=WordSize);
                    const size_t k = sched[j]-1;
                    for(size_t i=dims;i>0;--i)
                        bytes[++indx] = *(Hide::Cast<uint8_t>( &block[i] ) + k);
                }

            }


            template <typename T> static inline
            void Decode(Writable<T>             &block,
                        const Readable<uint8_t> &bytes,
                        const Readable<size_t>  &sched)
            {
                const size_t WordSize = sizeof(T); assert( sched.size() == WordSize );
                assert( block.size() * WordSize == bytes.size() );


                size_t       indx = 0;
                const size_t dims = block.size();
                for(size_t j=1;j<=WordSize;++j)
                {
                    assert(sched[j]>=1);
                    assert(sched[j]<=WordSize);
                    const size_t k = sched[j]-1;
                    for(size_t i=dims;i>0;--i)
                        *(Hide::Cast<uint8_t>( &block[i] ) + k) = bytes[++indx];
                }

            }



        };
    }

}


#endif // !Y_Information_ByteShuffle_Included

