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
    static inline void testShuffle(Core::Rand & ran)
    {

        for(size_t n=0; n <= 1000; n += ran.in(1,100) )
        {

            CxxArray<T>       source(n);
            CxxArray<uint8_t> target(n*sizeof(T));

            Random::Generate::Array(ran,source);

            Information::ByteShuffle::Encode(target,source);
            const bool     exists = source.size()>0;
            const uint32_t org32  = exists ? CRC32::Of( &source[1], target.size() ) : 0;
            source.ld(0);
            Information::ByteShuffle::Decode(source,target);
            if(exists)
            {
                const uint32_t crc32  =  CRC32::Of( &source[1], target.size() );
                Y_ASSERT(crc32==org32);
            }
        }

    }

    template <typename T>
    static inline void schedShuffle(Writable<uint8_t>       &target,
                                    Writable<T>             &source,
                                    const Readable<size_t>  &sched)
    {

        Information::ByteShuffle::Encode(target,source,sched);

        const bool     exists = source.size()>0;
        const uint32_t org32  = exists ? CRC32::Of( &source[1], target.size() ) : 0;
        if(false)
        {
            Hexadecimal::Display(std::cerr, Hide::Cast<uint8_t>(&source[1]), target.size() ) << std::endl;
            Hexadecimal::Display(std::cerr, &target[1], target.size()) << std::endl;
        }
        source.ld(0);
        Information::ByteShuffle::Decode(source,target,sched);
        if(exists)
        {
            //Hexadecimal::Display(std::cerr, Hide::Cast<uint8_t>(&source[1]), target.size() ) << std::endl;
            const uint32_t crc32  =  CRC32::Of( &source[1], target.size() );
            Y_ASSERT(crc32==org32);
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
            std::cerr << perm << " : ";
            for(size_t n=0;n<=100; n += ran.in<size_t>(1,10) )
            {
                (std::cerr << "/" << n).flush();
                const size_t      bs = n * sizeof(T);
                CxxArray<T>       source(n);
                CxxArray<uint8_t> target(bs);
                schedShuffle<T>(target, Random::Generate::Array(ran,source),perm);
            }
            std::cerr << std::endl;
        } while(perm.next());

    }


}

Y_UTEST(info_shuffle)
{

    Core::Rand ran;

    testShuffle<float>(ran);

    if(false)
        testSchedShuffle<float>(ran);
    //testSchedShuffle<double>(ran);

}
Y_UDONE()

