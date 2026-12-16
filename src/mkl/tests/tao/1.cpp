
#include "y/mkl/tao/device.hpp"
#include "y/utest/run.hpp"

#include "y/container/cxx/array.hpp"
#include "y/system/wall-time.hpp"

#include "y/random/type-gen.hpp"
#include "y/core/rand.hpp"

using namespace Yttrium;
using namespace MKL;

namespace
{

    template <typename T>
    static inline
    void DivByProc(Tao::Tile1D &tile, Writable<T> &array, const T &den)
    {
        for(size_t i=tile.offset,j=tile.length;j>0;++i,--j)
        {
            array[i]/=den;
        }
    }

    template <typename T>
    static inline
    uint64_t DivBy(Tao::Device &dev, Writable<T> &array, const T &den)
    {
        const uint64_t mark = System::WallTime::Ticks();
        dev.remapT1D(array.size());
        dev(DivByProc<T>,array,den);
        return System::WallTime::Ticks() - mark;
    }

    template <typename T>
    static inline
    uint64_t DivBy(Writable<T> &array, const T &den)
    {
        const uint64_t mark = System::WallTime::Ticks();
        for(size_t i=array.size();i>0;--i) array[i] /= den;
        return System::WallTime::Ticks() - mark;
    }

    template <typename T> static inline
    double collect(apn         & seq,
                   apn         & par,
                   Core::Rand  & ran,
                   Tao::Device & dev,
                   Writable<T> & arr)
    {
        const T ten = 10;
        const T den = Random::Gen<T>::Get(ran) + ten;
        seq += DivBy(    Random::Generate::Array(ran,arr), den);
        par += DivBy(dev,Random::Generate::Array(ran,arr), den);
        return apn::Ratio<double>(seq,par);
    }

    static const size_t WarmUp = 100;
    static double       errMax = 1e-5;

    template <typename T>
    static inline
    double compute(const size_t dim, Core::Rand &ran, Tao::Device &dev)
    {
        CxxArray<T> arr(dim);
        apn seq, par;

        double oldRho = 0;
        for(size_t i=0;i<WarmUp;++i)
        {
            oldRho = collect(seq,par,ran,dev,arr);
            (std::cerr << std::setw(8) << dim << " : " << std::setw(15) << oldRho << "    \r").flush();
        }

        while(true)
        {
            const double rho = collect(seq,par,ran,dev,arr);
            const double err = fabs(rho-oldRho)/rho;
            (std::cerr << std::setw(8) << dim << " : " << std::setw(15) << rho << " \\pm " << std::setw(15) << (err*100.0) << "%    \r").flush();
            if(err<=errMax)
            {
                std::cerr << std::endl;
                return rho;
            }
            oldRho = rho;
         }


    }



}

#include "y/ascii/convert.hpp"
#include "y/format/decimal.hpp"
#include "y/string/format.hpp"
#include "y/stream/libc/output.hpp"

Y_UTEST(tao1)
{

    const size_t       one = 1;
    Core::Rand         ran;
    Concurrent::Engine eng = Concurrent::SIMD::InParallel(0);
    Tao::Device        dev(eng);

    {
        const size_t numCores = eng->size();
        const String fileName = Formatted::Get("score%s.txt", Decimal(numCores).c_str() );
        OutputFile::Overwrite(fileName);
        for(unsigned p=3;p<=20;++p)
        {
            const size_t dim = one << p;
            const double rho = compute<double>(dim,ran,dev);
            OutputFile fp(fileName,true);
            fp("%u %.15g\n",p,rho);
        }
    }

#if 0
    const size_t       dim = argc>1 ? ASCII::Convert::To<size_t>(argv[1],"dim",0) : 1000;
    Y_PRINTV(dim);
    errMax                 = argc>2 ? ASCII::Convert::To<double>(argv[2],"err",0) : errMax;
    Y_PRINTV(errMax);
    compute<double>(dim,ran,dev);
#endif

}
Y_UDONE()

