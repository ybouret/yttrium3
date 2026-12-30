#include "y/utest/run.hpp"
#include "y/type/va/encoder.hpp"


using namespace Yttrium;


namespace
{
    static inline void DummyFunction(void)
    {
        std::cerr << "In Dummy Function" << std::endl;
    }

}


Y_UTEST(type_va_codec)
{
    Y_SIZEOF(VaEncoder);
    Y_SIZEOF(VaEncoder::Method);

    VaEncoder vp;
    Y_PRINTV(vp);

    int a = 0x1234;
    Y_PRINTV(vp<<a);

    vp.free();

    void (*proc)(void) = DummyFunction;
    {
        union {
            void (*func)(void);
            void  *args;
        } alias = { proc };
        std::cerr << "proc @" << alias.args << std::endl;
    }
    proc();
    Y_PRINTV(vp.fpush(proc));



}
Y_UDONE()

