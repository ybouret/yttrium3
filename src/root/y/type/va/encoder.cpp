
#include "y/type/va/encoder.hpp"
#include "y/format/hexadecimal.hpp"
#include <cstring>

namespace Yttrium
{


    VaEncoder & VaEncoder:: setup() noexcept
    {
        wptr = Coerce(base) = static_cast<uint8_t *>( memset(wksp,0,sizeof(wksp) ) );
        return *this;
    }

    VaEncoder:: VaEncoder() noexcept :
    Container(),
    Recyclable(),
    base(0),
    wptr(0),
    wksp()
    {
        setup();
    }

    VaEncoder:: VaEncoder(const VaEncoder &other) noexcept :
    Container(),
    Recyclable(),
    base(0),
    wptr(0),
    wksp()
    {
        setup();
        const size_t n = other.size();
        memcpy(wksp,other.wksp,n);
        wptr += n;
    }

    VaEncoder:: ~VaEncoder() noexcept
    {

    }

    size_t VaEncoder:: size() const noexcept
    {
        return wptr-base;
    }

    size_t VaEncoder:: capacity() const noexcept
    {
        return sizeof(wksp);
    }

    void VaEncoder:: free() noexcept
    {
        (void) memset(wptr = base,0,sizeof(wksp));
    }

    std::ostream & operator<<(std::ostream &os, const VaEncoder &self)
    {
        os << '[';
        size_t i = self.size();
        if(i>0)
        {
            const uint8_t *p = self.base;
            os << Hexadecimal::LowerByte[*(p++)];
            for(--i;i>0;--i)
                os << ',' << Hexadecimal::LowerByte[*(p++)];
        }
        os << ']';
        return os;
    }

    VaEncoder & VaEncoder:: store(const void * const buffer, const size_t length) noexcept
    {
        assert(buffer);
        assert(length);
        
        assert( available() >= length );
        const uint8_t *p = static_cast<const uint8_t *>(buffer);
        for(size_t i=length;i>0;--i)
            *(wptr++) = *(p++);
        return *this;
    }

    VaEncoder & VaEncoder:: store(const void * const addr) noexcept
    {
        return store(&addr,sizeof(addr));
    }


    const uint8_t * VaEncoder:: head() const noexcept
    {
        return base;
    }

    const uint8_t * VaEncoder:: last() const noexcept
    {
        return wptr;
    }

    VaEncoder & VaEncoder:: skip() noexcept
    {
        assert( available() );
        *(wptr++) = 0xff;
        return *this;
    }

}
