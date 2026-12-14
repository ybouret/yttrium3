#include "y/mkl/tao/hypersphere.hpp"
#include "y/utest/run.hpp"
#include "y/random/mt19937.hpp"
#include "y/stream/libc/output.hpp"
#include "y/string/format.hpp"
#include "y/container/cxx/array.hpp"
#include "y/hide.hpp"
#include "y/format/hexadecimal.hpp"
#include "y/stream/libc/output.hpp"
#include "y/apex/rational.hpp"
#include "y/string/env/convert.hpp"
#include "y/stream/gz/output.hpp"
#include "y/stream/bz2/output.hpp"

#include "y/information/bwt/transformer.hpp"

#include <cstring>

using namespace Yttrium;
using namespace MKL;

namespace
{

    template <typename T>
    static inline
    void EncodeBytes(Writable<uint8_t> &target, const Readable<T> &source)
    {
        const size_t WordSize = sizeof(T);
        assert(target.size() == WordSize * source.size() );
        for(size_t i=source.size();i>0;--i)
        {
            const T       &       src = source[i];
            const uint8_t * const s   = Hide::Cast<uint8_t>(&src);
            for(size_t j=0;j<WordSize;++j)
            {
                target[1+(i-1)*WordSize+j] = s[j];
            }
        }
    }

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
    const size_t             iter = EnvironmentConvert::To<size_t>("ITER",10);

    for(unsigned dims=2;dims<=3;++dims)
    {
        const String fileName = Formatted::Get("hypersphere%u.txt",dims);
        OutputFile   fp(fileName);

        CxxArray<double> u(dims);
        for(size_t n=1;n<=100;++n)
        {
            sphere(u);
            savePoint(fp,u);
        }
    }

    Y_PRINTV(iter);

    Information::BWT_Transformer bwt;
    uint64_t                     hist[256];

    for(unsigned dims=2;dims<=4;++dims)
    {
        CxxArray<double>   u(dims);
        const size_t       ulen = dims * sizeof(double);
        apn                denom = 0;
        memset(hist,0,sizeof(hist));
        CxxArray<uint8_t>  tr(ulen);

        {
            const String binName = Formatted::Get("sphere%u.bin",dims);
            const String gzName  = Formatted::Get("sphere%u.bgz.gz",dims);
            const String bz2Name = Formatted::Get("sphere%u.bbz.bz2",dims);

            OutputFile   fp(binName);
            GZ::Output   gz(gzName,9);
            BZ2::Output  bz(bz2Name,9,250);

            // collect binary data
            for(size_t i=0;i<iter;++i)
            {
                sphere(u);
                const uint8_t * const p = Hide::Cast<uint8_t>( u() );

                for(size_t j=0;j<ulen;++j)
                {
                    hist[ p[j] ]++;
                    ++denom;
                }
                fp.write(p,ulen);
                gz.write(p,ulen);
                bz.write(p,ulen);

                if(0==i)
                {
                    Hexadecimal::Display(std::cerr,p,ulen) << std::endl;
                    //const size_t primary = bwt.encode(tr(),p,ulen);
                    //Hexadecimal::Display(std::cerr,tr(),ulen) << " / " << primary << std::endl;
                    EncodeBytes(tr,u);
                    Hexadecimal::Display(std::cerr,tr(),ulen) << std::endl;

                }
                
            }
        }

        if(false)
        {
            const String fileName = Formatted::Get("hist%u.txt",dims);
            OutputFile   fp(fileName);
            for(unsigned j=0;j<256;++j)
            {
                const apn numer = hist[j];
                const apq rho(numer,denom);
                fp("%u %.15g\n",j,rho.ratio<double>());
            }
        }
    }


}
Y_UDONE()

