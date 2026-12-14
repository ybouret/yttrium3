
#include "y/counting/schedule.hpp"
#include "y/string.hpp"
#include "y/format/decimal.hpp"

namespace Yttrium
{
    Schedule:: ~Schedule() noexcept {}

    Schedule:: Schedule(const Cardinality n) noexcept :
    Counting(n),
    ContiguousReadable<size_t>()
    {
    }


    String Schedule:: str() const
    {
        const size_t n = size();
        if(n>0)
        {
            String res = Decimal( (*this)[1] ).c_str();
            for(size_t i=2;i<=n;++i)
            {
                res += '-';
                res += Decimal( (*this)[i] ).c_str();
            }
            return res;
        }
        else
            return String();
    }

}


