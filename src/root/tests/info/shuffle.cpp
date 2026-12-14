#include "y/information/byte-shuffle.hpp"
#include "y/utest/run.hpp"
#include "y/check/crc32.hpp"
#include "y/container/cxx/array.hpp"
#include "y/core/rand.hpp"
#include "y/random/type-gen.hpp"
#include "y/format/hexadecimal.hpp"
#include "y/system/rtti.hpp"

using namespace Yttrium;

namespace
{
    template <typename T>
    static inline
    void testShuffle(Core::Rand &ran)
    {
        std::cerr << "test" << RTTI::CXX<T>() << std::endl;
        for(size_t n=0;n<=1000;++n)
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
}

Y_UTEST(info_shuffle)
{

    Core::Rand ran;
    testShuffle<float>(ran);
    testShuffle<double>(ran);
}
Y_UDONE()

