
//! \file

#ifndef Y_Type_VaDecoder_Included
#define Y_Type_VaDecoder_Included 1

#include "y/config/setup.hpp"

namespace Yttrium
{

    class VaEncoder;

    class VaDecoder
    {
    public:
        VaDecoder(const VaEncoder &) noexcept;
        ~VaDecoder() noexcept;

        template <typename T> inline
        T & get() noexcept
        {
            return *static_cast<T *>( query() );
        }

        void skip() noexcept; //!< debug only

        template <typename FUNCTION> inline
        FUNCTION fpull() {
            union {
                void *  addr;
                FUNCTION func;
            } alias = { query() };
            return alias.func;
        }


        template <typename METHOD> inline
        METHOD mpull() {
            union {
                char   buf[ sizeof(METHOD) ];
                METHOD meth;
            } alias;
            query(alias.buf,sizeof(METHOD));
            return alias.meth;
        }



    private:
        Y_Disable_Copy_And_Assign(VaDecoder);
        const VaEncoder &encoder;
        const uint8_t   *rptr;

        void   query(void * const buffer, const size_t length) noexcept;
        void * query() noexcept;

    };

}

#endif // !Y_Type_VaDecoder_Included

