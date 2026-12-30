
//! \file

#ifndef Y_Type_VaDecoder_Included
#define Y_Type_VaDecoder_Included 1

#include "y/config/setup.hpp"

namespace Yttrium
{

    class VaEncoder;

    //__________________________________________________________________________
    //
    //
    //
    //! Decoding Persistent Arguments
    //
    //
    //__________________________________________________________________________
    class VaDecoder
    {
    public:
        //______________________________________________________________________
        //
        //
        // C++
        //
        //______________________________________________________________________
        VaDecoder(const VaEncoder &) noexcept; //!< setup
        ~VaDecoder()                 noexcept; //!< cleanup

        //______________________________________________________________________
        //
        //
        // Methods
        //
        //______________________________________________________________________

        //! \return persistent argument reference
        template <typename T> inline
        T & get() noexcept {
            return *static_cast<T *>( query() );
        }


        //! \return FUNCTION/METHOD
        template <typename T> inline
        T pull() {
            union {
                char   buff[ sizeof(T) ];
                T      type;
            } alias;
            query(alias.buff,sizeof(T));
            return alias.type;
        }

        void skip() noexcept; //!< debug only


    private:
#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
        Y_Disable_Copy_And_Assign(VaDecoder);
        const VaEncoder & encoder;
        const uint8_t   * rptr;

        void   query(void * const buffer, const size_t length) noexcept;
        void * query() noexcept;
#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)
    };

}

#endif // !Y_Type_VaDecoder_Included

