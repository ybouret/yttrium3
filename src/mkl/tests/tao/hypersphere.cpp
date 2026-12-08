#include "y/mkl/tao/hypersphere.hpp"
#include "y/utest/run.hpp"
#include "y/random/mt19937.hpp"
#include "y/stream/libc/output.hpp"
#include "y/string/format.hpp"
#include "y/container/cxx/array.hpp"

using namespace Yttrium;
using namespace MKL;

namespace
{
    template <typename T>
    static inline
    void savePoint(OutputStream &fp, const Readable<T> &u)
    {
        fp("%15g", (double)u[1]);
        for(size_t i=2;i<=u.size();++i)
            fp(" %.15g", (double) u[i]);
        fp << '\n';
    }
}

Y_UTEST(tao_hypersphere)
{

    Random::SharedBits       sharedBits = new Random::MT19937();
    Tao::Hypersphere<double> sphere(sharedBits);

    for(unsigned dims=1;dims<=3;++dims)
    {
        const String fileName = Formatted::Get("sphere%u.txt",dims);
        OutputFile   fp(fileName);

        CxxArray<double> u(dims);
        for(size_t n=1;n<=100;++n)
        {
            sphere(u);
            savePoint(fp,u);
        }

    }



}
Y_UDONE()

