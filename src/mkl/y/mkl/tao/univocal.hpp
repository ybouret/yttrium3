//! \file

#ifndef Y_MKL_Tao_Univocal_Included
#define Y_MKL_Tao_Univocal_Included 1

#include "y/container/writable.hpp"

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
                class Code;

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

            private:
                Y_Disable_Copy_And_Assign(Univocal); //!< discarded
                Code * const code;                   //!< inner code
            };
        }

    }

}

#endif // !Y_MKL_Tao_Univocal_Included

