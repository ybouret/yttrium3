
#include "y/mkl/algebra/eigen.hpp"
#include "y/utest/run.hpp"
#include "y/random/type-gen.hpp"
#include "y/core/rand.hpp"
#include "y/container/cxx/array.hpp"

using namespace Yttrium;
using namespace MKL;

namespace
{
    template <typename T>
    void testJacobi(Core::Rand &ran)
    {
        Eigen::Jacobi<T>   jacobi;
        Cameo::Addition<T> xadd;
        for(size_t n=1;n<=8;++n)
        {
            std::cerr << "-- Dimensions = " << n << " --" << std::endl;
            Matrix<T>   a(n,n);
            Matrix<T>   v(n,n);
            CxxArray<T> d(n);

            //------------------------------------------------------------------
            //
            // create symmetric matrix
            //
            //------------------------------------------------------------------
            for(size_t i=1;i<=n;++i)
            {
                for(size_t j=i;j<=n;++j)
                {
                    a[i][j] = a[j][i] = Random::Gen<T>::Get(ran);
                }
            }
            std::cerr << "a=" << a << std::endl;

            //------------------------------------------------------------------
            //
            // perform Jacobi decomposition
            //
            //------------------------------------------------------------------
            if(!jacobi(v,d,a))
            {
                std::cerr << "# failure" << std::endl;
                continue;
            }
            std::cerr << "v=" << v << std::endl;
            std::cerr << "d=" << d << std::endl;

            //------------------------------------------------------------------
            //
            // Test eigenvectors from v'
            //
            //------------------------------------------------------------------
            const Matrix<T> eigv(TransposeOf,v);
            CxxArray<T>     av(n);
            CxxArray<T>     dv(n);
            for(size_t i=1;i<=n;++i)
            {
                const Readable<T> &vec = eigv[i];
                const T            lam = d[i];

                for(size_t j=1;j<=n;++j) dv[j] = lam * vec[j];
                a.mul(av,vec);

                xadd.ldz();
                for(size_t j=n;j>0;--j)
                {
                    const T delta = av[j] - dv[j];
                    xadd << Fabs<T>(delta);
                }
                std::cerr << "\terr" << i << "=" << std::setw(12) << xadd();
                for(size_t j=i+1;j<=n;++j)
                {
                    std::cerr << " " << std::setw(12) << xadd.dot(vec,eigv[j]);
                }
                std::cerr << std::endl;
            }

        }
    }
}

Y_UTEST(algebra_jacobi)
{
    XRealOutput::Mode = XRealOutput::Compact;

    Core::Rand ran;

    testJacobi<float>(ran);
    testJacobi<double>(ran);
    testJacobi<long double>(ran);

    testJacobi< XReal<float> >(ran);
    testJacobi< XReal<double> >(ran);
    testJacobi< XReal<long double> >(ran);
}
Y_UDONE()

