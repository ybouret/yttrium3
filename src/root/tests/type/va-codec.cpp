#include "y/utest/run.hpp"
#include "y/type/va/encoder.hpp"
#include "y/type/va/decoder.hpp"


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

    {
        uint16_t a = 0x1234;
        uint32_t b = 0x4567;
        Y_PRINTV(vp<<a);
        Y_PRINTV(vp<<b);
        {
            VaDecoder ap(vp);
            uint16_t & aref = ap.get<uint16_t>();
            Y_CHECK( &aref == &a );
            uint32_t & bref = ap.get<uint32_t>();
            Y_CHECK( &bref == &b );
        }

    }




    vp.free();

    void (*proc)(void) = DummyFunction;
    proc();
    Y_PRINTV(vp.fpush(proc));



}
Y_UDONE()

