
//! \file

#ifndef Y_Ink_Ops_Collect_Included
#define Y_Ink_Ops_Collect_Included 1

#include "y/ink/pixmap.hpp"
#include "y/field/2d.hpp"
#include "y/check/static.hpp"

namespace Yttrium
{
    namespace Ink
    {
        namespace Ops
        {

            template <typename T, const unit_t N>
            class Collect : public Field::In2D<T>
            {
            public:
                typedef Field::In2D<T>          FieldType;
                typedef typename FieldType::Row RowType;
                typedef Field::Coord2D          CoordType;
                typedef Field::Layout2D         LayoutType;

                template <typename UID>
                inline explicit Collect(const UID &cname) :
                FieldType( cname, LayoutType( CoordType(-N,-N), CoordType(N,N)) )
                {
                    Y_STATIC_CHECK(N>=0,BadSize);
                }

                inline virtual ~Collect() noexcept
                {
                }

                template <typename U>
                void operator()(const Pixmap<U> &source,
                                const unit_t     x,
                                const unit_t     y)
                {
                    assert(source.contains(x,y));
                    for(unit_t j=N;j>=-N;--j)
                    {
                        const typename Pixmap<U>::Row & src = source[j+y];
                        RowType                       & tgt = (*this)[j];
                        for(unit_t i=N;i>=-N;--i)
                            tgt[i] = source[i+x];
                    }
                }





            private:
                Y_Disable_Copy_And_Assign(Collect);
            };

        }

    }

}

#endif // !Y_Ink_Ops_Collect_Included
