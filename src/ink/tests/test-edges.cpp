#include "y/ink/image/formats.hpp"
#include "y/core/rand.hpp"
#include "y/utest/run.hpp"

#include "y/core/max.hpp"
#include "y/mkl/api/sqrt.hpp"
#include "y/color/conversion.hpp"

#include "y/color/ramp.hpp"
#include "y/ink/ops/convert.hpp"

namespace Yttrium
{
    namespace Ink
    {

        class Gradient : public Pixmap<float>
        {
        public:
            typedef V2D<Type>      vertex;
            typedef Pixmap<vertex> Vertices;

            explicit Gradient(const unit_t W, const unit_t H);
            virtual ~Gradient() noexcept;

            template <typename T>
            inline void compute(Tile &tile, const Pixmap<T> &pxm)
            {
                typedef typename Pixmap<T>::Row SourceRow;
                Type &local_gmax = (tile.as<Type>() = zero);
                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment     s  = tile[k];
                    const unit_t      y  = s.start.y;
                    const SourceRow & rm = pxm[y-1];
                    const SourceRow & r0 = pxm(y);
                    const SourceRow & rp = pxm[y+1];
                    Vertices::Row   & v_y = v(y);
                    Row             & g_y = (*this)(y);
                    for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                    {
                        ConstType dx  = (Type) r0[x+1] - (Type) r0[x-1];
                        ConstType dy  = (Type) rp(x)   - (Type) rm(x);
                        ConstType g2  = dx*dx + dy*dy;

                        if(g2<=zero)
                        {
                            v_y(x) = zvtx;
                        }
                        else
                        {
                            ConstType g = MKL::Sqrt<Type>(g2);
                            InSituMax(local_gmax,g_y(x) = g);
                            v_y(x) = vertex(dx/g,dy/g);
                        }

                    }
                }
            }

            template <typename T>
            void of(Broker &broker, const Pixmap<T> &pxm)
            {
                //--------------------------------------------------------------
                // sanity check
                //--------------------------------------------------------------
                assert(gotSameWxH(pxm));


                //--------------------------------------------------------------
                // prepare broker
                //--------------------------------------------------------------
                broker.map(*this);
                broker.ensureLocalCaches( sizeof(Type) );
                
                //--------------------------------------------------------------
                // compute per tile
                //--------------------------------------------------------------
                broker.invoke(pxm, *this, & Gradient:: compute<T> );

                //--------------------------------------------------------------
                // reduction to get max
                //--------------------------------------------------------------
                size_t i = broker.size();
                gmax = broker.sub(i).as<Type>();
                for(--i;i>0;--i) InSituMax(gmax, broker.sub(i).as<Type>() );
            }

            



            Vertices       v;
            Type           gmax;
            ConstType      zero;
            const vertex   zvtx;

        private:
            Y_Disable_Copy_And_Assign(Gradient);
        };

    }
}

namespace Yttrium
{
    namespace Ink
    {
        Gradient:: Gradient(const unit_t W, const unit_t H) :
        Pixmap<float>(W,H),
        v(W,H),
        zero(0),
        zvtx(zero,zero)
        {

        }

        Gradient:: ~Gradient() noexcept
        {

        }
    }

}


using namespace Yttrium;

#include "y/color/x11.hpp"

Y_UTEST(edges)
{
    Concurrent::Engine seqEngine = Concurrent::SIMD::Sequential();
    Concurrent::Engine parEngine = Concurrent::SIMD::InParallel(0);

    Ink::Broker seq(seqEngine);
    Ink::Broker par(parEngine);

    Ink::Formats & fdb = Ink::Formats::Std();

    static const Color::RGBA32 rampColors[] = { Y_Black, Y_Blue, Y_Red, Y_White };
    const Color::Ramp          rampBase("ramp",rampColors,sizeof(rampColors)/sizeof(rampColors[0]));

    if(argc>1)
    {
        const String       imgName = argv[1];
        const Ink::Image   img     = fdb.load(imgName,0);
        Ink::Pixmap<float> gs(img.w,img.h);
        Ink::Ops::Convert(seq,gs,Color::Convert::RGBATo<float>,img);


        fdb.save(img, "img.png", 0);
        fdb.save(seq,Color::Convert::ToRGBA<float>,gs,"gs.png",0);


        Ink::Gradient    grad(img.w,img.h);
        grad.of(seq,gs);

        const Color::RampOf<float> ramp(rampBase,0,grad.gmax);
        fdb.save(seq,ramp,grad,"grad.png",0);



    }


}
Y_UDONE()


