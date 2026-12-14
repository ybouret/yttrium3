#include "y/information/byte-shuffle.hpp"
#include "y/utest/run.hpp"
#include "y/check/crc32.hpp"
#include "y/container/cxx/array.hpp"
#include "y/core/rand.hpp"
#include "y/random/type-gen.hpp"
#include "y/format/hexadecimal.hpp"
#include "y/system/rtti.hpp"
#include "y/counting/permutation.hpp"

using namespace Yttrium;

namespace
{
    template <typename T>
    static inline
    void testShuffle(Core::Rand &ran)
    {
        std::cerr << "test" << RTTI::CXX<T>() << std::endl;
        for(size_t n=0;n<=1000; n += ran.in<size_t>(1,100) )
        {
            const size_t      blockSize = n * sizeof(T);
            CxxArray<T>       w(n);
            CxxArray<uint8_t> b(blockSize);

            for(size_t iter=0;iter<8;++iter)
            {
                Random::Generate::Array(ran,w);
                Information::ByteShuffle::Encode(b,w);
                const uint32_t    org32 = CRC32::Of(w(),blockSize);
                //const uint32_t    enc32 = CRC32::Of(b(),blockSize);
                w.ld(0);
                Information::ByteShuffle::Decode(w,b);
                const uint32_t    dec32 = CRC32::Of(w(),blockSize);
                Y_ASSERT(dec32==org32);
            }
        }
    }

    template <typename T>
    static inline void schedShuffle(Writable<uint8_t>       &target,
                                    Writable<T>             &source,
                                    const Readable<size_t>  &sched)
    {
        Y_ASSERT( sizeof(T) == sched.size() );
        Y_ASSERT( sizeof(T) * source.size() == target.size() );



        size_t indx = 0;
        for(size_t j=1;j<=sched.size();++j)
        {
            const size_t k = j-1;
            for(size_t i=1;i<=source.size();++i)
            {
                const uint8_t * const p = Hide::Cast<uint8_t>( &source[i] );
                target[++indx] = p[k];
            }
        }

        if(source.size())
        {
            Hexadecimal::Display(std::cerr, Hide::Cast<uint8_t>(&source[1]), target.size() ) << std::endl;
        }



    }


    template <typename T>
    static inline
    void testSchedShuffle(Core::Rand &ran)
    {
        static const size_t WordSize = sizeof(T);
        Permutation         perm(WordSize);

        std::cerr << "testSchedShuffle" << RTTI::CXX<T>() << " => #" << perm.total << std::endl;
        perm.boot();
        do
        {
            std::cerr << perm << std::endl;
            for(size_t n=0;n<=10;n += ran.in<size_t>(1,10) )
            {
                const size_t      bs = n * sizeof(T);
                CxxArray<T>       source(n);
                CxxArray<uint8_t> target(bs);

                schedShuffle<T>(target, Random::Generate::Array(ran,source),perm);

            }
        } while(perm.next());



    }


}

Y_UTEST(info_shuffle)
{

    Core::Rand ran;

    testShuffle<float>(ran);
    testShuffle<double>(ran);

    testSchedShuffle<float>(ran);
    //testSchedShuffle<double>(ran);

}
Y_UDONE()

