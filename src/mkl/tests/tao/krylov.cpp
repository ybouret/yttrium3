#include "y/container/matrix.hpp"
#include "y/mkl/tao/orthogonal.hpp"
#include "y/mkl/tao/univocal.hpp"

#include "y/core/rand.hpp"
#include "y/random/type-gen.hpp"

#include "y/utest/run.hpp"
#include "y/core/clamp.hpp"
#include "y/stream/libc/output.hpp"
#include "y/stream/gz/output.hpp"
#include "y/stream/bz2/output.hpp"

#include "y/format/decimal.hpp"
#include "y/string/format.hpp"

#include "y/information/byte-shuffle.hpp"
#include "y/container/cxx/array.hpp"

using namespace Yttrium;
using namespace MKL;

namespace
{


    template <typename T> static inline
    void saveVec(OutputStream &fp, const Readable<T> &v)
    {
        fp.write( &v[1], v.size() * sizeof(T) );
    }

    template <typename T> static inline
    void saveVec(OutputStream      &fp,
                 const Readable<T> &v,
                 Writable<uint8_t> &b)
    {

        Y_ASSERT(b.size() == v.size() * sizeof(T) );
        Information::ByteShuffle::Encode(b,v);
        fp.write(&b[1],b.size());
    }



    template <typename T>
    static inline void testKrylov(Core::Rand &ran,
                                  const size_t dims,
                                  size_t       dmax)
    {

        // prepare resources
        assert(dims>=2);
        dmax= Clamp<size_t>(1,dmax,dims);

        Tao::Orthogonal<T> orthogonal;
        Tao::Univocal<T>   univocal;

        // build random symmetric matrix
        Matrix<T> A(dims,dims);
        for(size_t i=1;i<=dims;++i)
        {
            for(size_t j=i;j<=dims;++j)
            {
                A[i][j] = A[j][i] = Random::Gen<T>::Get(ran);
            }
        }

        const Decimal label  = Decimal(dims);
        const String  fpName = Formatted::Get("krylov%s.bin",     label.c_str() );
        const String  gzName = Formatted::Get("krylov%s.bgz.gz",  label.c_str() );
        const String  bzName = Formatted::Get("krylov%s.bbz.bz2", label.c_str() );

        const String  fpNameEnc = Formatted::Get("enc-krylov%s.bin",     label.c_str() );
        const String  gzNameEnc = Formatted::Get("enc-krylov%s.bgz.gz",  label.c_str() );
        const String  bzNameEnc = Formatted::Get("enc-krylov%s.bbz.bz2", label.c_str() );

        OutputFile   fp(fpName);
        GZ::Output   gz(gzName,9);
        BZ2::Output  bz(bzName,BZ2::Output::maxBlockSize100k,BZ2::Output::maxWorkFactor);

        OutputFile   fpEnc(fpNameEnc);
        GZ::Output   gzEnc(gzNameEnc,9);
        BZ2::Output  bzEnc(bzNameEnc,BZ2::Output::maxBlockSize100k,BZ2::Output::maxWorkFactor);

        CxxArray<uint8_t> tmp(dims*sizeof(T));

        // store Krylov space
        Matrix<T> Kr(dmax,dims);

        // generate first vector
        while( !univocal(Random::Generate::Array(ran,Kr[1])) )
            ;

        std::cerr << "-- initialized dimensions = " << dims << std::endl;
        saveVec(fp,Kr[1]);
        saveVec(gz,Kr[1]);
        saveVec(bz,Kr[1]);

        saveVec(fpEnc,Kr[1],tmp);
        saveVec(gzEnc,Kr[1],tmp);
        saveVec(bzEnc,Kr[1],tmp);

        // iterate
        for(size_t i=2;i<=dmax;++i)
        {
            std::cerr << "-- computing " << std::setw(6) << i << " / " << std::setw(6) << dmax << std::endl;
            const Readable<T> &u = Kr[i-1];
            Writable<T>       &v = Kr[i];
            A.mul(v,u);

            bool ok = true;
            for(size_t j=1;j<i;++j)
            {
                if( !orthogonal.kept(v,Kr[j]) )
                {
                    ok = false;
                    break;
                }
            }

            if(!ok)
            {
                std::cerr << "was not ok..." << std::endl;
                break;
            }
            univocal(v);

            saveVec(fp,v);
            saveVec(gz,v);
            saveVec(bz,v);

            saveVec(fpEnc,v,tmp);
            saveVec(gzEnc,v,tmp);
            saveVec(bzEnc,v,tmp);

            if(false)
            {
                std::cerr << "u[" << i << "] = " << v << std::endl;
                std::cerr << "\t" << univocal.Ls(v);
                for(size_t j=1;j<i;++j)
                    std::cerr << ":" << orthogonal.dot(Kr[j],v);
                std::cerr << std::endl;
            }
        }










    }

}


#include "y/ascii/convert.hpp"

Y_UTEST(tao_krylov)
{
    Core::Rand ran;


    if(argc>1)
    {
        const size_t dims = ASCII::Convert::To<size_t>(argv[1],"dims",0);
        size_t       dmax = dims;
        if(argc>2)   dmax = ASCII::Convert::To<size_t>(argv[2],"dmax",0);

        testKrylov<float>(ran,dims,dmax);

    }
    else
    {
        std::cerr << "need dims [dmax]" << std::endl;
    }

}
Y_UDONE()



