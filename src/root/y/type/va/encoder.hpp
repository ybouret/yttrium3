//! \file

#ifndef Y_Type_VaEncoder_Included
#define Y_Type_VaEncoder_Included 1


#include "y/container.hpp"
#include "y/ability/recyclable.hpp"
#include "y/ostream-proto.hpp"
#include "y/calculus/meta2.hpp"
#include <cassert>

namespace Yttrium
{

#define Y_VaEncoder() \
Container(),          \
Recyclable(),         \
base(0),              \
wptr(0),              \
wksp()

    //__________________________________________________________________________
    //
    //
    //
    //! Encoding Persistent Arguments
    //
    //
    //__________________________________________________________________________
    class VaEncoder : public Container, public Recyclable
    {
    public:
        //______________________________________________________________________
        //
        //
        // Definitions
        //
        //______________________________________________________________________
        typedef void (VaEncoder::*Method)(void);
        static const size_t MinNumArgs = 3;
        static const size_t SizePerArg = sizeof(void*);
        static const size_t MethodSize = sizeof(Method);
        static const size_t InvokeSize = MethodSize + SizePerArg;
        static const size_t LargerSize = InvokeSize + MinNumArgs * SizePerArg;
        static const size_t CodingSize = MetaNextPowerOfTwo<LargerSize>::Value;

        //______________________________________________________________________
        //
        //
        // C++
        //
        //______________________________________________________________________
        explicit VaEncoder()         noexcept; //!< setup
        virtual ~VaEncoder()         noexcept; //!< cleanup
        VaEncoder(const VaEncoder &) noexcept; //!< duplicate
        Y_OSTREAM_PROTO(VaEncoder);            //!< display binary content

        template <typename T> inline
        explicit VaEncoder(T type) noexcept : Y_VaEncoder()
        {
            setup()(type);
        }


        template <typename OBJECT, typename METHOD> inline
        explicit VaEncoder(OBJECT &object, METHOD &method) noexcept :
        Y_VaEncoder()
        {
            setup()(object,method);
        }


        //______________________________________________________________________
        //
        //
        // Interface
        //
        //______________________________________________________________________
        virtual void   free()           noexcept;
        virtual size_t size()     const noexcept;
        virtual size_t capacity() const noexcept;

        //______________________________________________________________________
        //
        //
        // Methods
        //
        //______________________________________________________________________

        //! store a persistent argument address
        /**
         \param args any argument
         \return *this*
         */
        template <typename ARGS> inline
        VaEncoder & operator<<(ARGS &args) noexcept {
            return store(&args);
        }

        //! store a persistent FUNCTION/METHOD
        /**
         \param type C-Function or C++ methods
         \return *this*
         */
        template <typename T> inline
        VaEncoder & operator()(T type) noexcept {
            union {
                T      type;
                char   buff[sizeof(T)];
            } alias = { type };
            return store(alias.buff,sizeof(T));
        }


        //! store a persitent object/method pair
        /**
         \param object persistent object
         \param method object's method
         \return *this*
         */
        template <typename OBJECT, typename METHOD> inline
        VaEncoder & operator()(OBJECT &object,
                               METHOD  method) {
            return store(&object)(method);
        }


        
        VaEncoder     & skip()       noexcept; //!< debug only usage
        const uint8_t * head() const noexcept; //!< \return base
        const uint8_t * last() const noexcept; //!< \return wptr


    private:
#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
        Y_Disable_Assign(VaEncoder);
        VaEncoder & setup() noexcept;
        VaEncoder & store(const void * const, const size_t) noexcept;
        VaEncoder & store(const void *const) noexcept;

        uint8_t * const base;
        uint8_t *       wptr;
        uint8_t         wksp[CodingSize];
#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)
    };
}

#endif // !Y_Type_VaEncoder_Included

