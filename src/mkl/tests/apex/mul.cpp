#include "y/apex/k/dft.hpp"
#include "y/apex/k/mul.hpp"
#include "y/apex/k/cmp.hpp"

#include "y/utest/run.hpp"

#include "y/core/rand.hpp"
#include "y/format/human-readable.hpp"
#include "y/ascii/convert.hpp"
#include "y/system/wall-time.hpp"

#include "y/format/percent.hpp"

#include "y/apex/rational.hpp"
#include "y/container/sequence/vector.hpp"
#include "y/core/min.hpp"
#include "y/format/decimal.hpp"

#include "y/mkl/statistics/variance.hpp"
#include "y/mkl/statistics/average.hpp"
#include "y/core/hsort.hpp"
#include "y/mkl/root/zbis.hpp"

#include "y/mkl/interpolation/continuous.hpp"
#include "y/mkl/interpolation/polynomial.hpp"
#include "y/random/shuffle.hpp"
#include "y/string/format.hpp"

#include "y/string/env/convert.hpp"

using namespace Yttrium;
using namespace Apex;
using namespace MKL;

namespace
{


    template <typename WORD>
    static inline
    void CheckMem(const size_t nbits)
    {
        std::cerr << "CheckMem<" <<sizeof(WORD) * 8 << "> @" << nbits << std::endl;

        typedef Keg<WORD>          KegType;
        Core::Rand                 ran;
        Vector< AutoPtr<KegType> > vec;
        for(size_t i=256;i>0;--i)
        {
            // debugging
            const AutoPtr< KegType > lhs = KegType::MakeRandom(ran, nbits);
            const AutoPtr< KegType > rhs = KegType::MakeRandom(ran, nbits);
            const AutoPtr< KegType > dft = KegDFT::Compute(*lhs, *rhs);
            vec << dft; Y_ASSERT( dft.isEmpty() );
        }

        Random::Shuffle(ran, vec(), vec.size());


    }


    static const size_t WarmUp     = 1000;
    static const size_t Storage    = 1024 * 1024;
    static double       maxRhoErr  = 5e-3;

    template <typename WORD, typename CORE> static inline
    double CompareDFT(double &dftScore,
                      double &mulScore,
                      const size_t nbits)
    {

        typedef Keg<WORD> KegType;
        (std::cerr << "\t" << std::setw(4) << nbits << " bits : ").flush();

        Core::Rand              ran;
        System::WallTime        chrono;
        Vector<double>          rho(WithAtLeast,Storage);
        Cameo::Addition<double> xadd(Storage);
        apn      dftSum;
        apn      mulSum;
        apn      count  =  0;
        double   rhoAve = -1;
        uint64_t last   =  0;

        while (true)
        {
            ++count;

            const AutoPtr< KegType > lhs = KegType::MakeRandom(ran, nbits);  assert(lhs.isValid()); assert(nbits == lhs->bits);
            const AutoPtr< KegType > rhs = KegType::MakeRandom(ran, nbits);  assert(rhs.isValid()); assert(nbits == rhs->bits);

            // gather timings
            uint64_t                 m64 = System::WallTime::Ticks();
            const AutoPtr< KegType > dft = KegDFT::Compute(*lhs, *rhs);
            {
                const uint64_t ell = System::WallTime::Ticks() - m64;
                dftSum += ell;
            }

            m64 = System::WallTime::Ticks();
            const AutoPtr< KegType > mul = KegMul::Compute<WORD, CORE>(lhs->word, lhs->words, rhs->word, rhs->words);
            {
                const uint64_t ell = System::WallTime::Ticks() - m64;
                mulSum += ell;
            }


            Y_ASSERT( __Zero__ == KegCmp::ResultFor(*mul,*dft) );


            const apq dftAve = dftSum / count; dftScore = dftAve.ratio<double>();
            const apq mulAve = mulSum / count; mulScore = mulAve.ratio<double>();

            {
                const apq apRho(mulSum,dftSum);
                rho << apRho.ratio<double>(); assert( count == rho.size() );
            }

            {
                const uint64_t    now = chrono.Ticks();
                const long double ell = chrono(now-last);
                if(ell >= 0.2L)
                {
                    (std::cerr << '.').flush();
                    last = now;
                }
            }

            if (count < WarmUp)
                continue;

            rhoAve              = MKL::Statistics::Average::Of(rho,xadd);
            const double rhoVar = MKL::Statistics::Variance::Of(rho,rhoAve,xadd);
            const double rhoErr = std::sqrt( rhoVar / (double) rho.size() );

            if(rhoErr<maxRhoErr)
            {
                //std::cerr << "\t" << rhoAve << " | err=" << rhoErr << std::endl;
                std::cerr << std::endl;
                return rhoAve;
            }

        }

    }


}

#include "y/stream/libc/output.hpp"

namespace
{
    static const char logName[] = "apex-mul.txt";

    template <typename WORD, typename CORE> static inline
    void TestDFT()
    {
        std::cerr << std::endl;
        const size_t        wbits = sizeof(WORD) * 8;
        const size_t        cbits = sizeof(CORE) * 8;
        static const size_t one=1;

        std::cerr << "TestDFT " << std::setw(2) << wbits << " | " << std::setw(2) << cbits << std::endl;

        Vector<double> x,y;
        for(unsigned p=16;p>=6;--p)
        {
            const size_t bits = one<<p;
            double       dft  = 0;
            double       mul  = 0;
            const double rho  = std::log( CompareDFT<uint32_t,uint64_t>(dft,mul,bits) );
            //OutputFile     fp(fileName,true);
            //fp("%s %g %g %g\n", Decimal(p).c_str(), rho, dft, mul);
            x << (double)p;
            y << rho;
        }

       // std::cerr << "x=" << x << std::endl;
        //std::cerr << "y=" << y << std::endl;


        for(size_t i=1;i<y.size();++i)
        {
            const double ycurr = y[i];
            if(ycurr>=0) continue;
            if(y[i+1]>=y[i])
            {
                x.adjust(i);
                y.adjust(i);
                break;
            }
        }


        Core::HSort::Make(x(), x.size(), Sign::Increasing<double>, y());
        OutputFile fp(logName,true);
        fp("%2s %2s", Decimal(wbits).c_str(), Decimal(cbits).c_str() );
        if(y.head()<0&&y.tail()>0)
        {
            std::cerr << "Looking For Optimal Ratio..." << std::endl;


            ContinuousInterpolation<double,PolynomialInterpolation> F(x,y);
            Triplet<double> xx = { x.head(), 0, x.tail() };
            Triplet<double> yy = { y.head(), 0, y.tail() };
            ZBis<double>   solve;

            const double popt   = solve(F,xx,yy);
            const double rbits  = pow(2.0,popt);
            const double rbytes = ceil(rbits/8.0);
            std::cerr << "popt       = " << popt   << std::endl;
            std::cerr << "real_bits  = " << rbits  << std::endl;
            std::cerr << "real_bytes = " << rbytes << std::endl;
            fp(" %10g %10g",rbits,rbytes);
        }
        else
        {
            std::cerr << "No optimal ratio found..." << std::endl;
            fp << " -1 -1";
        }
        fp << '\n';

    }

}


Y_UTEST(apex_mul)
{
    static const size_t one=1;

    maxRhoErr = EnvironmentConvert::To<double>("ERR",maxRhoErr);
    Y_PRINTV(maxRhoErr);

    for(unsigned p=0;p<=12;++p)
    {
        CheckMem<uint8_t>(one<<p);
        CheckMem<uint16_t>(one<<p);
        CheckMem<uint32_t>(one<<p);
    }

    OutputFile::Overwrite(logName);

    if(false)
    {
        TestDFT<uint8_t,uint16_t>();
        TestDFT<uint8_t,uint32_t>();
        TestDFT<uint8_t,uint64_t>();

        TestDFT<uint16_t,uint32_t>();
        TestDFT<uint16_t,uint64_t>();
    }
    
    TestDFT<uint32_t,uint64_t>();



}
Y_UDONE()
