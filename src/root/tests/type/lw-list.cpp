#include "y/utest/run.hpp"

namespace Yttrium
{
    class VaEncoder
    {
    public:
        typedef void *            Addr;
        typedef void (VaEncoder::*Meth)(void);

        VaEncoder()  noexcept;
        ~VaEncoder() noexcept;

    private:
        Y_Disable_Assign(VaEncoder);
        void         init() noexcept;

        char * const base;
        char *       wptr;
        char         wksp[128];
    };
}


#include <cstring>
namespace Yttrium
{

    void VaEncoder:: init() noexcept
    {
        wptr = Coerce(base) = static_cast<char *>( memset(wksp,0,sizeof(wksp) ) );
    }

    VaEncoder:: VaEncoder() noexcept :
    base(0),
    wptr(0),
    wksp()
    {
        init();
    }

    VaEncoder:: ~VaEncoder() noexcept
    {

    }
}



using namespace Yttrium;



Y_UTEST(type_va_codec)
{
    Y_SIZEOF(VaEncoder);
    Y_SIZEOF(VaEncoder::Addr);
    Y_SIZEOF(VaEncoder::Meth);


}
Y_UDONE()

