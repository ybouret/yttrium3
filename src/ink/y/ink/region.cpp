
#include "y/ink/region.hpp"

#include "y/core/min.hpp"
#include "y/core/max.hpp"

#include "y/concurrent/member.hpp"

namespace Yttrium
{
    namespace Ink
    {

        Region:: ~Region() noexcept
        {
        }

        Region:: Region() noexcept :
        lower(),
        upper()
        {
        }

        Region:: Region(const Region &region) noexcept :
        lower(region.lower),
        upper(region.upper)
        {
        }

        std::ostream & operator<<(std::ostream &os, const Region &region)
        {
            if(region.isEmpty())
            {
                os << Concurrent::Member::Empty;
            }
            else
            {
                os << '[' << region.lower << "->" << region.upper << ']';
            }
            return os;
        }

        Region:: Region(const Point lo, const Point up) noexcept :
        lower(lo),
        upper(up)
        {
        }

        Region & Region:: operator=(const Region &region) noexcept
        {
            Coerce(lower) = region.lower;
            Coerce(upper) = region.upper;
            return *this;
        }



        Region & Region:: operator<<(const Point p) noexcept
        {
            if( isEmpty() )
            {
                Coerce(lower) = Coerce(upper) = p;
            }
            else
            {
                InSituMin( Coerce(lower.x), p.x);
                InSituMin( Coerce(lower.y), p.y);

                InSituMax( Coerce(upper.x), p.x);
                InSituMax( Coerce(upper.y), p.y);
            }

            return *this;
        }

        Region & Region:: setEmptyFrom(const Area &a) noexcept
        {
            Coerce(upper.x) = 0;
            Coerce(upper.y) = 0;

            Coerce(lower.x) = a.xt;
            Coerce(lower.y) = a.yt;

            assert( isEmpty() );
            return *this;
        }

        Region & Region:: setValidFrom(const Area &a) noexcept
        {
            Coerce(lower.x) = 0;
            Coerce(lower.y) = 0;

            Coerce(upper.x) = a.xt;
            Coerce(upper.y) = a.yt;

            assert( isValid() );
            return *this;
        }


        bool Region:: isEmpty() const noexcept
        {
            return (lower.x>upper.x) || (lower.y>upper.y);
        }

        bool Region:: isValid() const noexcept
        {
            return (lower.x<=upper.x) && (lower.y<=upper.y);
        }

        Region & Region:: operator<<(const Region &region) noexcept
        {

            if( isEmpty() )
                return (*this) = region;
            else
            {
                if(region.isValid())
                {
                    InSituMin( Coerce(lower.x), region.lower.x);
                    InSituMin( Coerce(lower.y), region.lower.y);

                    InSituMax( Coerce(upper.x), region.upper.x);
                    InSituMax( Coerce(upper.y), region.upper.y);
                }
                // else do nothing
            }
            return *this;
        }

        bool Area:: contains(const Region &r) const noexcept
        {
            if( r.isValid() )
            {
                return contains(r.lower) && contains(r.upper);
            }
            else
                return false;
        }
    }

}
