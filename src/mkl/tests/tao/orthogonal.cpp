

#include "y/mkl/tao/univocal.hpp"
#include "y/mkl/tao/orthogonal.hpp"
#include "y/mkl/tao/norm.hpp"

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
    void testOrthogonal(Core::Rand &ran)
    {
        typedef typename Tao::Norm<T>::ScalarType S;
        typename Tao::Norm<T>::SAddition sadd;
        Tao::Univocal<T>                 univocal;
        Tao::Orthogonal<T>               orthogonal;
        const S                          s0 = 0;

        std::cerr << "testOrthogonal" << RTTI::CXX<T>() << std::endl;

        for(size_t dims=1;dims<=4;++dims)
        {
            CxxArray<T> u(dims);
        GEN:
            const S u2 = Tao::Norm<T>::L2(sadd,Random::Generate::Array(ran,u));
            if(u2<=s0) goto GEN;
            std::cerr << "u  = " << u  << std::endl;

            CxxArray<T> U(CopyOf,u);
            univocal(U);

            CxxArray<T> v(dims); Random::Generate::Array(ran,v);
            CxxArray<T> V(CopyOf,v);

            const bool onFull = orthogonal.kept(v,u,u2);
            const bool onUnit = orthogonal.kept(V,U);

            if(onFull)
            {
                std::cerr << "w=" << v << std::endl;
            }
            else
            {
                std::cerr << "(-) colinear" << std::endl;
            }


            if(onUnit)
            {
                std::cerr << "W=" << V << std::endl;
            }
            else
            {
                std::cerr << "(-) Colinear" << std::endl;
            }



        }

    }


}


Y_UTEST(tao_orthogonal)
{
    Core::Rand ran;
    testOrthogonal<float>(ran);
}
Y_UDONE()

