//! \file

#ifndef Y_MKL_Tao_Hypershpere_Included
#define Y_MKL_Tao_Hypershpere_Included 1

#include "y/mkl/tao/norm.hpp"
#include "y/random/gaussian.hpp"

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
            //! place points on Hypersphere
            //
            //
            //__________________________________________________________________
            template <typename T>
            class Hypersphere
            {
            public:
                //______________________________________________________________
                //
                //
                // Definitions
                //
                //______________________________________________________________
                typedef Norm<T>  NormType;
                typedef typename NormType::ScalarType ScalarType;
                typedef typename NormType::SAddition  SAddition;

                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________

                //! setup \param shbits shared bits for inner gaussian generator
                inline explicit Hypersphere(const Random::SharedBits &shbits) :
                gran(shbits),
                sadd()
                {}

                //! cleanup
                inline virtual ~Hypersphere() noexcept {}

                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________

                //! generate  random vector on its unit hypersphere
                /**
                 \param u output unit vector in R^u.size()
                 */
                inline void operator()(Writable<T> &u)
                {
                    assert(u.size()>0);
                    const size_t dims = u.size();
                    for(size_t i=dims;i>0;--i) u[i] = gran();
                    const ScalarType           den  = NormType::Slow(sadd,u);
                    for(size_t i=dims;i>0;--i) u[i] /= den;
                }

                //______________________________________________________________
                //
                //
                // Members+
                //
                //______________________________________________________________
                Random::Gaussian<T> gran; //!< gaussian generator
                SAddition           sadd; //!< scaling for norm

            private:
                Y_Disable_Copy_And_Assign(Hypersphere); //!< discarded

            };
        }

    }

}

#endif // !Y_MKL_Tao_Hypershpere_Included

