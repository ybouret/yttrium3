//! \file

#ifndef Y_MKL_Tao_Orthogonal_Included
#define Y_MKL_Tao_Orthogonal_Included 1

#include "y/cameo/addition.hpp"
#include "y/core/max.hpp"

namespace Yttrium
{

    namespace MKL
    {

        namespace Tao
        {
            //__________________________________________________________________
            //
            //
            //
            //! Orthogonality management
            //
            //
            //__________________________________________________________________
            template <typename T>
            class Orthogonal
            {
            public:
                //______________________________________________________________
                //
                //
                // Definitions
                //
                //______________________________________________________________
                Y_Args_Expose(T,Type);                             //!< aliases
                typedef typename ScalarFor<Type>::Type ScalarType; //!< alias
                typedef Cameo::Addition<Type>          XAddition;  //!< alias

                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________
                inline explicit Orthogonal() : xadd(), s0(0) {} //!< setup
                inline virtual ~Orthogonal() noexcept {}        //!< cleanup

                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________

                // TODO: use dimension 1
                inline bool kept(Writable<Type>       &v,
                                 const Readable<Type> &u,
                                 const ScalarType     &u2)
                {
                    // sanity check
                    assert( v.size() > 0);
                    assert( u.size() > 0);
                    assert( u.size() == v.size() );
                    assert(u2>s0);

                    // remove projection
                    const Type uv = xadd.dot(u,v);
                    ScalarType am = s0;
                    for(size_t i=v.size();i>0;--i)
                        InSituMax(am, Fabs<Type>( v[i] -= (uv*u[i])/u2 ) );

                    // check not zero => got orthogonal part
                    return (am>s0);
                }

                // TODO: use dimension 1
                inline bool kept(Writable<Type>       &v,
                                 const Readable<Type> &u)
                {
                    // sanity check
                    assert( v.size() > 0);
                    assert( u.size() > 0);
                    assert( u.size() == v.size() );

                    // remove projection
                    const Type uv = xadd.dot(u,v);
                    ScalarType am = s0;
                    for(size_t i=v.size();i>0;--i)
                        InSituMax(am, Fabs<Type>( v[i] -= (uv*u[i]) ) );

                    // check not zero => got orthogonal part
                    return (am>s0);
                }



                XAddition        xadd; //!< inner additions
                const ScalarType s0;   //!< pre-computed zero scalar


            private:
                Y_Disable_Copy_And_Assign(Orthogonal); //!< cleanup
            };
        }

    }

}

#endif // !Y_MKL_Tao_Orthogonal_Included


