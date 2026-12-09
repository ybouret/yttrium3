//! \file

#ifndef Y_MKL_Tao_Orthogonal_Included
#define Y_MKL_Tao_Orthogonal_Included 1

#include "y/container/writable.hpp"

namespace Yttrium
{

    namespace MKL
    {

        namespace Tao
        {
            template <typename T>
            class Orthogonal
            {
            public:
                class Code;

                explicit Orthogonal();
                virtual ~Orthogonal() noexcept;

                


            private:
                Y_Disable_Copy_And_Assign(Orthogonal);
                Code * const code;
            };
        }

    }

}

#endif // !Y_MKL_Tao_Orthogonal_Included


