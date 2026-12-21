
//! \file

#ifndef Y_Ink_Ops_ForEach_Included
#define Y_Ink_Ops_ForEach_Included 1

#include "y/ink/broker.hpp"

namespace Yttrium
{
    namespace Ink
    {
        namespace Ops
        {

            //! apply to each pixel
            /**
             \param tile   working tile
             \param pixmap source pixmap
             \param apply  protocol to apply
             */
            template <typename PIXMAP, typename APPLY>
            inline void ForEach(Tile &tile, PIXMAP &pixmap, APPLY &apply)
            {
                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment                s = tile[k];
                    const unit_t                 y = s.start.y;
                    typename       PIXMAP::Row & r = pixmap(y);
                    for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                        apply( r(x) );
                }
            }

            //! convert to each pixel
            /**
             \param tile    working tile
             \param pixmap  target pixmap
             \param convert conversion protocol
             \param origin  source pixmap
             */
            template <typename PIXMAP, typename CONVERT, typename ORIGIN>
            inline void ForEach(Tile &tile, PIXMAP &pixmap, CONVERT &convert, ORIGIN &origin)
            {
                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment                s = tile[k];
                    const unit_t                 y = s.start.y;
                    typename       PIXMAP::Row & r = pixmap(y);
                    const typename ORIGIN::Row & o = origin(y);
                    for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                        r(x) = convert(o(x));
                }
            }

        }

    }

}

#endif // !Y_Ink_Ops_ForEach_Included

