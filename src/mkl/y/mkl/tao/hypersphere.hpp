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
                class Code;

                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________

                //! setup with shared bits for inner gaussian generator
                explicit Hypersphere(const Random::SharedBits &);


                //! cleanup
                virtual ~Hypersphere() noexcept;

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
                void operator()(Writable<T> &u);



            private:
                Y_Disable_Copy_And_Assign(Hypersphere); //!< discarded
                Code * const code; //!< inner code
            };
        }

    }

}

#endif // !Y_MKL_Tao_Hypershpere_Included

