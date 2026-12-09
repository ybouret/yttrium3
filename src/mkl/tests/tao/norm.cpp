#include "y/mkl/tao/norm.hpp"
#include "y/utest/run.hpp"
#include "y/random/type-gen.hpp"
#include "y/core/rand.hpp"
#include "y/container/sequence/vector.hpp"
#include "y/system/rtti.hpp"
#include "y/container/cxx/array.hpp"

using namespace Yttrium;
using namespace MKL;

namespace
{
    template <typename T>
    static inline
    void testNorm(Core::Rand &ran)
    {
        std::cerr << std::endl;
        std::cerr << "TestNorm for " << RTTI::CXX<T>() << std::endl;
        typedef typename ScalarFor<T>::Type S;
        Cameo::Addition<S> sadd;
        const size_t       dims = 1 + ran.leq<size_t>(10);

        Vector<T> v(WithAtLeast,dims);
        for(size_t i=dims;i>0;--i)
            v << Random::Gen<T>::Get(ran);

        std::cerr << "v=" << v << std::endl;
        const S L2   = Tao::Norm<T>::L2(sadd,v);
        const S L1   = Tao::Norm<T>::L1(sadd,v);
        const S fast = Tao::Norm<T>::Fast(sadd,v);
        const S slow = Tao::Norm<T>::Slow(sadd,v);

        Y_PRINTV(L2);
        Y_PRINTV(L1);
        Y_PRINTV(fast);
        Y_PRINTV(slow);
        Y_PRINTV(fast-slow);

        for(size_t i=dims;i>0;--i)
        {
            v[i] /= slow;
        }
        std::cerr << "u=" << v << std::endl;
        const S L2bis = Tao::Norm<T>::L2(sadd,v);
        Y_PRINTV(L2bis);

    }


    template <typename T>
    static inline
    void testNormalize(Core::Rand &ran)
    {
        std::cerr << std::endl;
        std::cerr << "TestNormalize" << RTTI::CXX<T>() << std::endl;

        typedef typename ScalarFor<T>::Type S;
        Cameo::Addition<S> sadd;
        const S            zero = 0;
        const S            one  = 1;
        for(size_t dims=1;dims<=3;++dims)
        {

            CxxArray<T> v(dims);
        GEN:
            for(size_t i=dims;i>0;--i)
                v[i] = Random::Gen<T>::Get(ran);
            {
                const S den = Tao::Norm<T>::Slow(sadd,v);
                if(den<=zero) goto GEN;
                for(size_t i=dims;i>0;--i)
                    v[i] /= den;
            }

            std::cerr << "v=" << v << std::endl;
            const S L2 = Tao::Norm<T>::L2(sadd,v);
            const S Ls = Tao::Norm<T>::Slow(sadd,v);
            std::cerr << "L2-1=" << (L2 - one) << std::endl;
            std::cerr << "Ls-1=" << (Ls - one) << std::endl;


        }

    }

}

Y_UTEST(tao_norm)
{
    XRealOutput::Mode = XRealOutput::Compact;
    Core::Rand ran;

    testNorm<float>(ran);
    testNorm<double>(ran);
    testNorm<long double>(ran);

    testNorm< XReal<float> >(ran);
    testNorm< XReal<double> >(ran);
    testNorm< XReal<long double> >(ran);

    testNorm< Complex<float> >(ran);

    testNormalize<float>(ran);

}
Y_UDONE()

