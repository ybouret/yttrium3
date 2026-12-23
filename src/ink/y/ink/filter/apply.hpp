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

            template <typename T, typename U>
            static inline
            T Compute(const Filter<T> &F,
                      const Pixmap<U> &source,
                      const unit_t     x,
                      const unit_t     y)
            {
                assert(source.contains(x,y));
                T res = 0;
                for(const typename Filter<T>::Line *line=F.lines.head;line;line=line->next)
                {
                    const typename Pixmap<U>::Row &src = source[y+line->delta];
                    for(const typename Filter<T>::Coef *coef=line->head;coef;coef=coef->next)
                    {
                        res += coef->value * (T) src[x+coef->delta];
                    }
                }
                return res;
            }

#if 0
            template <typename T, typename U>
            V2D<T> Compute(const Filter<T> &Fx,
                           const Filter<T> &Fy,
                           const Pixmap<U> &source,
                           const unit_t     x,
                           const unit_t     y)
            {
                return V2D<T>( Compute<T,U>(Fx,source,x,y), Compute<T,U>(Fy,source,x,y) );
            }
#endif

        };


        template <typename T>
        class Filters
        {
        public:
            typedef typename Filter<T>::Handle FilterHandle;


            inline explicit Filters(const FilterHandle &hx,
                                    const FilterHandle &hy) noexcept :
            x(hx),
            y(hy)
            {
            }

            inline virtual ~Filters() noexcept {}

            
            const FilterHandle x;
            const FilterHandle y;

        private:
            Y_Disable_Assign(Filters);
        };

    }
}

#endif // !Y_Ink_Filter_Apply_Included

