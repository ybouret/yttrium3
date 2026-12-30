
#include "y/type/va/decoder.hpp"
#include "y/type/va/encoder.hpp"

namespace Yttrium
{
    VaDecoder:: VaDecoder(const VaEncoder &source) noexcept :
    encoder(source),
    rptr( source.head() )
    {
        
    }

    VaDecoder:: ~VaDecoder() noexcept
    {
    }

    void VaDecoder:: query(void * const buffer, const size_t length) noexcept
    {
        assert(buffer);
        assert(length);
        uint8_t * p = static_cast<uint8_t *>(buffer);
        for(size_t i=length;i>0;--i)
        {
            assert(rptr<encoder.last());
            *(p++) = *(rptr++);
        }
    }

    void * VaDecoder:: query() noexcept
    {
        void * addr = 0;
        query(&addr,sizeof(void*));
        return addr;
    }

    void VaDecoder:: skip() noexcept
    {
        assert(rptr<encoder.last());
        ++rptr;
    }



}
