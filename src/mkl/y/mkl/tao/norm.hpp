//! \file

#ifndef Y_MKL_TAO_Norm_Included
#define Y_MKL_TAO_Norm_Included 1

#include "y/cameo/addition.hpp"
#include "y/mkl/api/fabs.hpp"
#include "y/mkl/api/sqrt.hpp"
#include "y/mkl/api/mod2.hpp"
#include "y/core/max.hpp"
#include "y/container/matrix.hpp"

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
            //! Computing norms
            //
            //
            //__________________________________________________________________
            template <typename T>
            struct Norm
            {
                //______________________________________________________________
                //
                //
                // Definitions
                //
                //______________________________________________________________
                typedef typename ScalarFor<T>::Type ScalarType; //!< alias
                typedef Cameo::Addition<ScalarType> SAddition;  //!< alias


                //! L2 norm
                /**
                 \param sadd inner scalar additions
                 \param v    source vector
                 \return sum(v^2)
                 */
                static inline
                ScalarType L2(SAddition &sadd, const Readable<T> &v)
                {
                    sadd.ldz();
                    for(size_t i=v.size();i>0;--i)
                        sadd << Mod2<T>(v[i]);
                    return sadd();
                }



                //! L2 norm
                /**
                 \param sadd inner scalar additions
                 \param u    first source vector
                 \param v    second source vector
                 \return sum(|u-v|^2)
                 */
                static inline
                ScalarType L2(SAddition &sadd, const Readable<T> &u, const Readable<T> &v)
                {
                    sadd.ldz();
                    for(size_t i=v.size();i>0;--i)
                    {
                        const T delta = u[i] - v[i];
                        sadd << Mod2<T>(delta);
                    }
                    return sadd();
                }

                //! L2 norm
                /**
                 \param sadd inner scalar additions
                 \param lhs  first matrix
                 \param rhs  second matrix
                 \return sum(|lhs-rhs|^2)
                 */
                static inline
                ScalarType L2(SAddition &sadd, const Matrix<T> &lhs, const Matrix<T> &rhs)
                {
                    assert( lhs.gotSameMetricsThan(rhs) );
                    const LightArray<T> l = Coerce(lhs).asArray();
                    const LightArray<T> r = Coerce(rhs).asArray();
                    return L2(sadd,l,r);
                }

                //! L1 norm
                /**
                 \param sadd inner scalar additions
                 \param v    source vector
                 \return sum(|v|)
                 */
                static inline
                ScalarType L1(SAddition &sadd, const Readable<T> &v)
                {
                    sadd.ldz();
                    for(size_t i=v.size();i>0;--i)
                        sadd << Fabs<T>(v[i]);
                    return sadd();
                }

                //! L1 norm
                /**
                 \param sadd inner scalar additions
                 \param u    first source vector
                 \param v    second source vector
                 \return sum(|u-v|)
                 */
                static inline
                ScalarType L1(SAddition &sadd, const Readable<T> &u, const Readable<T> &v)
                {
                    sadd.ldz();
                    for(size_t i=v.size();i>0;--i)
                    {
                        const T delta = u[i] - v[i];
                        sadd << Fabs<T>(delta);
                    }
                    return sadd();
                }

                //! L1 norm
                /**
                 \param sadd inner scalar additions
                 \param lhs  first matrix
                 \param rhs  second matrix
                 \return sum(|lhs-rhs|)
                 */
                static inline
                ScalarType L1(SAddition &sadd, const Matrix<T> &lhs, const Matrix<T> &rhs)
                {
                    assert( lhs.gotSameMetricsThan(rhs) );
                    const LightArray<T> l = Coerce(lhs).asArray();
                    const LightArray<T> r = Coerce(rhs).asArray();
                    return L1(sadd,l,r);
                }


                //! fast |L2|^(1/2)
                /**
                 \param sadd inner scalar additions
                 \param v    source vector
                 \return L2(sadd,v)^(1/2)
                 */
                static inline
                ScalarType Fast(SAddition &sadd, const Readable<T> &v)
                {
                    const ScalarType l2 = L2(sadd,v);
                    return Sqrt<ScalarType>(l2);
                }


                //! |L2|^(1/2) without destructive underflow or overflow
                /**
                 \param sadd inner scalar additions
                 \param v    source vector
                 \return sqrt(L2)
                 */
                static inline
                ScalarType Slow(SAddition &sadd, const Readable<T> &v)
                {
                    //----------------------------------------------------------
                    // find maximum abs
                    //----------------------------------------------------------
                    sadd.ldz();
                    const size_t dims = v.size(); assert(dims>0);
                    ScalarType   amax = Fabs<T>(v[1]);
                    size_t       imax = 1;
                    for(size_t i=dims;i>1;--i)
                    {
                        const ScalarType a = Fabs<T>(v[i]);
                        if(a>amax)
                        {
                            amax = a;
                            imax = i;
                        }
                    }

                    //----------------------------------------------------------
                    // check maximum value
                    //----------------------------------------------------------
                    { const ScalarType zero = 0; if(amax<=zero) return zero; }

                    //----------------------------------------------------------
                    // feed additions
                    //----------------------------------------------------------
                    { const ScalarType one  = 1; sadd << one; }

                    for(size_t i=dims;i>imax;--i) {
                        const ScalarType rho = Fabs<T>(v[i]) / amax;
                        sadd << rho*rho;
                    }

                    for(size_t i=--imax;i>0;--i) {
                        const ScalarType rho = Fabs<T>(v[i]) / amax;
                        sadd << rho*rho;
                    }

                    //----------------------------------------------------------
                    // deduce norm
                    //----------------------------------------------------------
                    const ScalarType s2 = sadd();
                    return amax * Sqrt<ScalarType>(s2);
                }



            };


        }
    }
}


#endif // !Y_MKL_TAO_Norm_Included

