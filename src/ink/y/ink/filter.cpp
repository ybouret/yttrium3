#include "y/ink/filter.hpp"
#include "y/exception.hpp"
#include "y/calculus/isqrt.hpp"
#include "y/format/decimal.hpp"

namespace Yttrium
{
    namespace Ink
    {
        const char * const FilterCore:: CallSign = "Ink::Filter";

        FilterCore:: ~FilterCore() noexcept
        {
        }

        FilterCore::  FilterCore() noexcept
        {
        }


        FilterLayout FilterCore:: GetLayout(const size_t numItems)
        {
            static const size_t one = 0x1;
            if(numItems<=0) throw Specific::Exception(CallSign,"numItems=0");
            const size_t w = IntegerSquareRoot(numItems); assert(w>0);
            if(w*w != numItems) throw Specific::Exception(CallSign,"numItems=%s is not a square",       Decimal(numItems).c_str() );
            if(0 == (w&one))   throw Specific::Exception(CallSign,"numItems=%s gives an even width=%s", Decimal(numItems).c_str() , Decimal(w).c_str() );
            assert(w>=1); assert(one==(w&one));

            
            const unit_t n = (unit_t)( (w-1)>>1 );
            assert( 1 + 2* (size_t)n == w);

            const FilterLayout L( Field::Coord2D(-n,-n), Field::Coord2D(n,n) );
            assert(L->items==numItems);
            return L;
        }

    }
}

