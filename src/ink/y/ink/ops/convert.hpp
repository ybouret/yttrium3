
//! \file

#ifndef Y_Ink_Ops_Convert_Included
#define Y_Ink_Ops_Convert_Included 1

#include "y/ink/ops/for-each.hpp"

namespace Yttrium
{
    namespace Ink
    {
        namespace Ops
        {

            //! convert pixmap from origin
            /**
             \param broker broker
             \param pixmap target pixmap
             \param convert conversion protocol
             \param origin source pixmap
             */
            template <typename PIXMAP, typename CONVERT, typename ORIGIN> inline
            void Convert(Broker  & broker,
                         PIXMAP  & pixmap,
                         CONVERT & convert,
                         ORIGIN  & origin)
            {
                assert( pixmap.gotSameDimensionsThan(origin)  );
                broker(pixmap,ForEach<PIXMAP,CONVERT,ORIGIN>,convert,origin);
            }

        }

    }

}

#endif // !Y_Ink_Ops_Convert_Included

