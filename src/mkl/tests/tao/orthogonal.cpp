

#include "y/mkl/tao/univocal.hpp"
#include "y/mkl/tao/orthogonal.hpp"

#include "y/utest/run.hpp"
#include "y/random/type-gen.hpp"
#include "y/core/rand.hpp"
#include "y/system/rtti.hpp"
#include "y/container/cxx/array.hpp"

using namespace Yttrium;
using namespace MKL;

namespace
{
    template <typename T> static inline
    void testUnivocal(Core::Rand &ran)
    {
        Tao::Univocal<T> univocal;
        std::cerr << "testUnivocal" << RTTI::CXX<T>() << std::endl;

        for(size_t dims=1;dims<=4;++dims)
        {
            CxxArray<T> u(dims);
            for(size_t i=dims;i>0;--i)
                u[i] = Random::Gen<T>::Get(ran);

            std::cerr << "v=" << u << std::endl;
            univocal(u);
            std::cerr << "u=" << u << std::endl;
            std::cerr << std::endl;
        }

    }


}


Y_UTEST(tao_orthogonal)
{
    Core::Rand ran;
    testUnivocal<float>(ran);
}
Y_UDONE()

