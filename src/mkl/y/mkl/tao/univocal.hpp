//! \file

#ifndef Y_MKL_Tao_Univocal_Included
#define Y_MKL_Tao_Univocal_Included 1

#include "y/container/writable.hpp"
#include "y/mkl/api/scalar-for.hpp"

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
            //! Univocal/Unit Vectors construction
            //
            //
            //__________________________________________________________________
            template <typename T>
            class Univocal
            {
            public:
                //______________________________________________________________
                //
                //
                // Definitions
                //
                //______________________________________________________________
                class Code;
                typedef typename ScalarFor<T>::Type ScalarType; //!< alias

                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________
                explicit Univocal();           //!< setup
                virtual ~Univocal() noexcept;  //!< cleanup

                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________

                //! build from input vector
                /**
                 - make unit
                 - always more positive signs than negative signs
                 - first non zero coefficient is positive when same count of signs
                 \param v input/output vector
                 \return true if v was not nil and is now univocal
                 */
                bool operator()( Writable<T> &v );

                ScalarType L2(const Readable<T> &v); //!< \param v vector \return      |v|^2
                ScalarType Ls(const Readable<T> &v); //!< \param v vector \return slow |v|
                ScalarType Lf(const Readable<T> &v); //!< \param v vector \return fast |v|


            private:
                Y_Disable_Copy_And_Assign(Univocal); //!< discarded
                Code * const code;                   //!< inner code
            };
        }

    }

}

#endif // !Y_MKL_Tao_Univocal_Included

