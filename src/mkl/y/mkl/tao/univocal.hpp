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
            template <typename T>
            class Univocal
            {
            public:
                class Code;

                explicit Univocal();
                virtual ~Univocal() noexcept;

                bool operator()( Writable<T> &v );
                


            private:
                Y_Disable_Copy_And_Assign(Univocal);
                Code * const code;
            };
        }

    }

}

#endif // !Y_MKL_Tao_Univocal_Included

