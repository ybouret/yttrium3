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
            class Orthogonal : public Cameo::Addition<T>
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

                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________
                inline explicit Orthogonal() : s0(0)  {} //!< setup
                inline virtual ~Orthogonal() noexcept {}        //!< cleanup

                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________

                //! check what is kept from orthogonal part
                /**
                 \param v input/output vector
                 \param u vector from basis
                 \param u2 |u^2| >1
                 \return true iff orthogonal component if not zero
                 */
                inline bool kept(Writable<Type>       &v,
                                 const Readable<Type> &u,
                                 const ScalarType     &u2)
                {

                    //----------------------------------------------------------
                    // sanity check
                    //----------------------------------------------------------
                    assert( u.size() == v.size() );
                    const size_t dims = v.size();

                    switch(dims)
                    {
                        case 0: return false;
                        case 1: assert(u2>s0); return false;
                        default:
                            break;
                    }

                    //----------------------------------------------------------
                    // remove projection
                    //----------------------------------------------------------
                    ScalarType am = s0;
                    {
                        const Type uv = this->dot(u,v);
                        for(size_t i=dims;i>0;--i)
                            InSituMax(am, Fabs<Type>( v[i] -= (uv*u[i])/u2 ) );
                    }

                    //----------------------------------------------------------
                    // check not zero => got orthogonal part
                    //----------------------------------------------------------
                    return (am>s0);
                }

                //! check what is kept from orthogonal part
                /**
                 \param v input/output vector
                 \param u UNIT vector from basis
                 \return true iff orthogonal component if not zero
                 */
                inline bool kept(Writable<Type>       &v,
                                 const Readable<Type> &u)
                {


                    //----------------------------------------------------------
                    // sanity check
                    //----------------------------------------------------------
                    assert( u.size() == v.size() );
                    const size_t dims = v.size();

                    switch(dims)
                    {
                        case 0: return false;
                        case 1: return false;
                        default:
                            break;
                    }

                    //----------------------------------------------------------
                    // remove projection
                    //----------------------------------------------------------
                    ScalarType am = s0;
                    {
                        const Type uv = this->dot(u,v);
                        for(size_t i=dims;i>0;--i)
                            InSituMax(am, Fabs<Type>( v[i] -= (uv*u[i]) ) );
                    }

                    //----------------------------------------------------------
                    // check not zero => got orthogonal part
                    //----------------------------------------------------------
                    return (am>s0);
                }



                const ScalarType s0;   //!< pre-computed zero scalar


            private:
                Y_Disable_Copy_And_Assign(Orthogonal); //!< cleanup
            };
        }

    }

}

#endif // !Y_MKL_Tao_Orthogonal_Included


