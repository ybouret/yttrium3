#include "y/utest/run.hpp"
#include "y/type/va/encoder.hpp"
#include "y/type/va/decoder.hpp"


using namespace Yttrium;


namespace
{
    static inline void DummyFunction(void)
    {
        std::cerr << "\t\tIn Dummy Function" << std::endl;
    }


    struct DummyClass
    {
        typedef void (DummyClass::*Proto)(void);
        void doNothing(void)
        {
            std::cerr << "DummyClass.doNothing" << std::endl;
        }
    };

}


Y_UTEST(type_va_codec)
{

    VaEncoder vp;
    Y_PRINTV(vp);

     std::cerr << std::endl << "-- Testing args" << std::endl;
    {
        vp.skip();
        uint16_t a = 0x1234;
        uint32_t b = 0x4567;
        Y_PRINTV(vp<<a);
        vp.skip();
        vp.skip();
        Y_PRINTV(vp<<b);
        
        {
            VaDecoder ap(vp);
            ap.skip();
            uint16_t & aref = ap.get<uint16_t>();
            Y_CHECK( &aref == &a );

            ap.skip();
            ap.skip();
            uint32_t & bref = ap.get<uint32_t>();
            Y_CHECK( &bref == &b );
        }
        
    }



    std::cerr << std::endl << "-- Testing func" << std::endl;
    vp.free();

    typedef void (*ProcType)(void);
    {
        ProcType proc  = DummyFunction;
        proc();
        Y_PRINTV(vp.push(proc));
    }
    vp.skip();
    Y_PRINTV(vp.push(DummyFunction));

    {
        VaDecoder ap(vp);
        ProcType proc = ap.pull<ProcType>();
        proc();
        ap.skip();
        ap.pull<ProcType>()();

    }


    std::cerr << std::endl << "-- Testing meth" << std::endl;
    vp.free();
    DummyClass host;
    vp.skip();
    vp.skip();
    vp.skip();
    uint32_t data = 0x12345678;
    DummyClass::Proto const proto = & DummyClass::doNothing;
    Y_PRINTV( vp(host,proto).skip() << data );

    {
        VaDecoder ap(vp);
        ap.skip();
        ap.skip();
        ap.skip();
        DummyClass             &obj  = ap.get<DummyClass>(); Y_CHECK( &obj == &host );
        DummyClass::Proto const meth = ap.pull<DummyClass::Proto>();
        Y_CHECK(meth==proto);
        ap.skip();
        const uint32_t &dataRef = ap.get<uint32_t>();
        Y_CHECK(&dataRef == &data);

        (obj.*meth)();

    }

    Y_PRINTV(VaEncoder::MinNumArgs);
    Y_PRINTV(VaEncoder::SizePerArg);
    Y_PRINTV(VaEncoder::MethodSize);
    Y_PRINTV(VaEncoder::InvokeSize);
    Y_PRINTV(VaEncoder::LargerSize);
    Y_PRINTV(VaEncoder::CodingSize);


    Y_SIZEOF(VaEncoder);

}
Y_UDONE()

