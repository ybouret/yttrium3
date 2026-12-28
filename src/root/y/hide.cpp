
#include "y/hide.hpp"

namespace Yttrium
{
    void  *       Hide:: Address(void       * const addr) noexcept { return addr; }
    const void  * Hide:: Address(const void * const addr) noexcept { return addr; }


    void * Hide:: Shifted(void * const addr, const unit_t delta) noexcept
    {
        return static_cast<char *>(addr) + delta;
    }

    const void * Hide:: Shifted(const void * const addr, const unit_t delta) noexcept
    {
        return static_cast<const char *>(addr) + delta;
    }
}
