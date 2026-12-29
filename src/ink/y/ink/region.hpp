
//! \file

#ifndef Y_Ink_Region_Included
#define Y_Ink_Region_Included 1

#include "y/ink/area.hpp"

namespace Yttrium
{
    namespace Ink
    {

        class Region
        {
        public:
            Region() noexcept;
            ~Region() noexcept;
            Region(const Point, const Point)   noexcept;
            Region(const Region &)             noexcept;
            Region & operator=(const Region &) noexcept;

            Y_OSTREAM_PROTO(Region);

            Region & operator<<(const Point)    noexcept;
            Region & operator<<(const Region &) noexcept;
            Region & setEmptyFrom( const Area &) noexcept;
            Region & setValidFrom( const Area &) noexcept;

            bool     isEmpty() const noexcept;
            bool     isValid() const noexcept;
            
            const Point lower;
            const Point upper;
            
        };

    }

}

#endif // !Y_Ink_Region_Included

