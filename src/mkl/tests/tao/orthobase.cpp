#include "y/mkl/tao/univocal.hpp"
#include "y/mkl/tao/orthogonal.hpp"
#include "y/mkl/tao/norm.hpp"

#include "y/utest/run.hpp"
#include "y/random/type-gen.hpp"
#include "y/core/rand.hpp"
#include "y/system/rtti.hpp"
#include "y/container/cxx/array.hpp"
#include "y/core/list/cxx.hpp"
#include "y/pointer/auto.hpp"
#include "y/string/env/convert.hpp"
#include "y/string/format.hpp"

#include "y/stream/libc/output.hpp"
#include "y/stream/gz/output.hpp"
#include "y/format/decimal.hpp"


using namespace Yttrium;
using namespace MKL;

namespace
{

    template <typename T>
    class BVector : public Object, public CxxArray<T>
    {
    public:
        typedef typename Tao::Norm<T>::SAddition  SAddition;
        typedef typename Tao::Norm<T>::ScalarType S;

        inline explicit BVector(Core::Rand & ran,
                                const size_t dims,
                                SAddition  & sadd) :
        Object(),
        CxxArray<T>(dims),
        next(0),
        prev(0)
        {
        GEN:
            const S den = Tao::Norm<T>::Slow(sadd,Random::Generate::Array(ran,*this));
            if( Sign::LEQZ(den) ) goto GEN;
            for(size_t i=dims;i>0;--i)
                (*this)[i] /= den;
        }

        inline virtual ~BVector() noexcept {}

        BVector * next;
        BVector * prev;
    private:
        Y_Disable_Copy_And_Assign(BVector);
    };


    template <typename T>
    class BVectors : public CxxListOf< BVector<T> >
    {
    public:
        typedef BVector<T>               BVec;
        typedef typename BVec::SAddition SAddition;

        inline explicit BVectors(const size_t dims)   :
        CxxListOf<BVec>(),
        dimensions(dims),
        orthogonal(),
        univocal()
        {
            Y_ASSERT(dimensions>=2);
        }

        bool grow(Core::Rand & ran,
                  SAddition  & sadd)
        {

            if(this->size>=dimensions)
                return false;

            if(this->size<=0)
            {
                (void) this->pushTail( new BVec(ran,dimensions,sadd) );
            }
            else
            {
            GEN:
                AutoPtr< BVec > hVec = new BVec(ran,dimensions,sadd);
                {
                    BVec &          v  = *hVec;

                    for(const BVec *u=this->head;u;u=u->next)
                    {
                        if( ! orthogonal.kept(v,*u) )
                            goto GEN;
                    }
                    univocal(v);
                }
                this->pushTail( hVec.yield() );
            }

            return true;
        }



        inline virtual ~BVectors() noexcept
        {
        }


        void stats()
        {
            size_t i=1;
            for(const BVec *u=this->head;u;u=u->next,++i)
            {

                std::cerr << "u #" << std::setw(5) << i << ": ";
                std::cerr << univocal.Ls(*u);

                for(const BVec *v=u->next;v;v=v->next)
                {
                    std::cerr << " " << orthogonal.dot(*u,*v);
                }

                std::cerr << std::endl;
            }
        }

        void save(OutputStream &fp) const
        {
            const size_t vlen = dimensions * sizeof(T);
            for(const BVec *u=this->head;u;u=u->next)
            {
                fp.write( (*u)(), vlen );
            }
        }


        const size_t       dimensions;
        Tao::Orthogonal<T> orthogonal;
        Tao::Univocal<T>   univocal;

    private:
        Y_Disable_Copy_And_Assign(BVectors);
    };

    template <typename T> static inline
    void testOrthoBase(Core::Rand &ran,
                       const size_t dims,
                       const size_t vmax)
    {

        typedef  BVector<T>      BVec;
        typename BVec::SAddition sadd;
        BVectors<T>              base(dims);

        while( base.grow(ran,sadd)  )
        {
            std::cerr << "u" << base.size << " = " << *(base.tail) << std::endl;

            if(base.size>=vmax) break;
        }

        std::cerr << "-- stats: " << std::endl;
        base.stats();

        {
            const String fileName = Formatted::Get("base%s.bin", Decimal(dims).c_str());
            OutputFile   fp(fileName);
            base.save(fp);
        }

        {
            const String fileName = Formatted::Get("base%s.gz", Decimal(dims).c_str());
            GZ::Output   fp(fileName,9);
            base.save(fp);
        }

    }




}


Y_UTEST(tao_orthobase)
{
    Core::Rand ran;

    if(argc>1)
    {
        const size_t dims = ASCII::Convert::To<size_t>(argv[1],"dims",0);
        size_t       dmax = dims;
        if(argc>2)   dmax = ASCII::Convert::To<size_t>(argv[2],"dmax",0);

        testOrthoBase<double>(ran,dims,dmax);

    }
    else
    {
        std::cerr << "need dims [dmax]" << std::endl;
    }

}
Y_UDONE()

