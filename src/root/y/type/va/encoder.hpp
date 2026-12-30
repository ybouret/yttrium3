//! \file

#ifndef Y_Type_VaEncoder_Included
#define Y_Type_VaEncoder_Included 1


#include "y/container.hpp"
#include "y/ability/recyclable.hpp"
#include "y/ostream-proto.hpp"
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

        void            skip() noexcept; //!< debug only usage
        const uint8_t * head() const noexcept;
        const uint8_t * last() const noexcept;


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

#endif // !Y_Type_VaEncoder_Included

