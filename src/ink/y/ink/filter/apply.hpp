//! \file

#ifndef Y_Ink_Filter_Apply_Included
#define Y_Ink_Filter_Apply_Included 1

#include "y/ink/filter.hpp"
#include "y/ink/pixmap.hpp"

namespace Yttrium
{
    namespace Ink
    {

        struct FilterApply
        {

            template <typename T,typename U, typename V> static inline
            void Process(const Filter<T> &F,
                         Pixmap<U>       &target,
                         const Pixmap<V> &source)
            {
                
            }

        };

    }
}

#endif // !Y_Ink_Filter_Apply_Included

