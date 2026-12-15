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
#include "y/counting/permutation.hpp"
#include "y/vfs/local/fs.hpp"
#include "y/system/rtti.hpp"
#include "y/format/percent.hpp"


using namespace Yttrium;
using namespace MKL;

namespace
{


    template <typename T> static inline
    void saveVec(OutputStream &fp, const Readable<T> &v)
    {
        fp.write( &v[1], v.size() * sizeof(T) );
    }



    static inline String Gain(const apn& ini, const apn& end)
    {
        if (end > ini)
        {
            const apn    inc    = end - ini;
            const String res = Percent::Get(inc, ini);
            return "+ " + res;
        }
        else
        {
            const apn dec = ini - end;
            const String res = Percent::Get(dec, ini);
            return "- " + res;

        }
    }

    template <typename T>
    static inline void testKrylov(Core::Rand &ran,
                                  const size_t dims,
                                  size_t       dmax)
    {

        //----------------------------------------------------------------------
        //
        // prepare resources
        //
        //----------------------------------------------------------------------
        assert(dims>=2);
        dmax= Clamp<size_t>(1,dmax,dims);

        Tao::Orthogonal<T> orthogonal;
        Tao::Univocal<T>   univocal;

        //----------------------------------------------------------------------
        //
        // build random symmetric matrix
        //
        //----------------------------------------------------------------------
        Matrix<T> A(dims,dims);
        Random::Generate::Symmetric(ran,A);

        Matrix<T> Kr(dmax,dims);
        size_t    kdim = 1;
        while( !univocal( Random::Generate::Array(ran,Kr[kdim]) ) )
            ;

        std::cerr << "-- initialized" << std::endl;
        for(size_t i=2;i<=dmax;++i)
        {
            (std::cerr << "-- compute  " << std::setw(6) << i << " / " << std::setw(6) << dmax << "  \r").flush();

            // compute new vector
            Writable<T> &v = Kr[i];

            // try insert into Krylov space
            A.mul(v,Kr[i-1]);
            bool done = false;
            for(size_t j=1;j<i;++j)
            {
                if( !orthogonal.kept(v,Kr[j]) )
                {
                    done = true;
                    break;
                }
            }
            if(done) break;

            // polish
            univocal(v);
            kdim = i;
        }
        std::cerr << std::endl;
        std::cerr << "-- computed " << std::setw(6) << kdim << std::endl;

        const size_t        nobjs = kdim * dims;
        const size_t        ndata = nobjs * sizeof(T);
        const LightArray<T> block( &Kr[1][1], nobjs );
        CxxArray<uint8_t>   bytes( ndata );

        VFS & fs = LocalFS::Instance();
        const String outDir = "./krylov/";
        fs.createSubDirs(outDir);
        const String &tid = RTTI::Name<T>();
        const String root = outDir + tid + Decimal(dims).c_str();
        Permutation  perm( sizeof(T) );

        const apn fullSize = ndata;
        {
            const String fn = root + ".bin";
            OutputFile   fp(fn);
            fp.write( &block[1], ndata );
        }

        apn gzipSize;
        {
            const String fn = root + ".bin.gz";
            {
                GZ::Output   fp(fn, 9);
                fp.write(&block[1], ndata);
            }
            gzipSize = fs.getFileSize(fn);
        }

        apn gzipShuffleSize;
        {
            // binary byte shuffle
            const String fn = root + ".bbs.gz";
            {
                GZ::Output   fp(fn, 9);
                Information::ByteShuffle::Encode(bytes, block);
                fp.write(&bytes[1], ndata);
            }
            gzipShuffleSize = fs.getFileSize(fn);
        }

        Y_PRINTV(fullSize);
        Y_PRINTV(gzipSize);
        Y_PRINTV(gzipShuffleSize);
        Y_PRINTV(Gain(fullSize, gzipSize));
        Y_PRINTV(Gain(fullSize, gzipShuffleSize));


#if 0
        do
        {
            std::cerr << perm << std::endl;
            Information::ByteShuffle::Encode(bytes,block,perm);
            const String baseName = root + '_' + perm.str() + ".bin";
            {
                const String fn = baseName + ".gz";
                GZ::Output   fp(fn,9);
                fp.write( &bytes[1], ndata);
            }

            if(false)
            {
                const String fn = baseName + ".bz2";
                BZ2::Output   fp(fn,BZ2::Output::maxBlockSize100k,BZ2::Output::maxWorkFactor);
                fp.write( &bytes[1], ndata);
            }

        }
        while( perm.next() );
#endif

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
        testKrylov<double>(ran,dims,dmax);

    }
    else
    {
        std::cerr << test << " dims [dmax]" << std::endl;
    }

}
Y_UDONE()



