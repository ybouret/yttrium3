#include "y/utest/run.hpp"

#include "y/container.hpp"
#include "y/ostream-proto.hpp"
#include "y/ability/recyclable.hpp"

#include <cassert>

namespace Yttrium
{
    class VaEncoder : public Container, public Recyclable
    {
    public:
        typedef void (VaEncoder::*Method)(void);

        VaEncoder()  noexcept;
        ~VaEncoder() noexcept;
        VaEncoder(const VaEncoder &) noexcept;
        Y_OSTREAM_PROTO(VaEncoder);

        virtual void   free()           noexcept;
        virtual size_t size()     const noexcept;
        virtual size_t capacity() const noexcept;

        template <typename ARGS>
        VaEncoder & operator<<(ARGS &args) noexcept
        {
            return store(&args);
        }

        template <typename FUNCTION> inline
        VaEncoder &fpush(FUNCTION func) noexcept
        {
            assert(sizeof(FUNCTION) == sizeof(void *));
            union {
                FUNCTION f;
                void *   p;
            } alias = { func };
            return store(alias.p);
        }


        template <typename METHOD> inline
        VaEncoder &  mpush(METHOD meth) noexcept
        {
            assert(meth);
            assert(sizeof(METHOD) == sizeof(Method) );
        }

    private:
        Y_Disable_Assign(VaEncoder);
        VaEncoder & setup() noexcept;
        VaEncoder & store(const void * const, const size_t) noexcept;
        VaEncoder & store(const void *const) noexcept;

        uint8_t * const base;
        uint8_t *       wptr;
        uint8_t         wksp[128];
    };
}


#include <cstring>
#include "y/format/hexadecimal.hpp"


namespace
{
    static inline void DummyFunction(void)
    {
        std::cerr << "In Dummy Function" << std::endl;
    }

}
namespace Yttrium
{


    VaEncoder & VaEncoder:: setup() noexcept
    {
        wptr = Coerce(base) = static_cast<uint8_t *>( memset(wksp,0,sizeof(wksp) ) );
        return *this;
    }

    VaEncoder:: VaEncoder() noexcept :
    base(0),
    wptr(0),
    wksp()
    {
        setup();
    }

    VaEncoder:: VaEncoder(const VaEncoder &other) noexcept :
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



}



using namespace Yttrium;



Y_UTEST(type_va_codec)
{
    Y_SIZEOF(VaEncoder);
    Y_SIZEOF(VaEncoder::Method);

    VaEncoder vp;
    Y_PRINTV(vp);

    int a = 0x1234;
    Y_PRINTV(vp<<a);

    vp.free();

    void (*proc)(void) = DummyFunction;
    {
        union {
            void (*func)(void);
            void  *args;
        } alias = { proc };
        std::cerr << "proc @" << alias.args << std::endl;
    }
    proc();
    Y_PRINTV(vp.fpush(proc));



}
Y_UDONE()

