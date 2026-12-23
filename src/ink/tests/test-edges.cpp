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



        typedef Pixmap<float> GradMap;


        class Gradient : public GradMap
        {
        public:
            typedef V2D<Type>      Vertex;
            typedef Pixmap<Vertex> Vertices;


            explicit Gradient(const unit_t W, const unit_t H);
            virtual ~Gradient() noexcept;


            Vertices vtx;
            GradMap  lmo;  //!< local maxima only
            Type     gmax; //!< max value


        private:
            Y_Disable_Copy_And_Assign(Gradient);
        };



    }
}

namespace Yttrium
{
    namespace Ink
    {
        Gradient:: ~Gradient() noexcept
        {
        }

        Gradient:: Gradient(const unit_t W, const unit_t H) :
        GradMap(W,H),
        vtx(W,H),
        lmo(W,H)
        {
        }


    }

}



#if 0
namespace Yttrium
{
    namespace Ink
    {


        class Gradient : public GradMap
        {
        public:
            typedef V2D<Type>      Vertex;
            typedef Pixmap<Vertex> Vertices;
            static const unsigned  HBytes = 256;

            explicit Gradient(const unit_t W, const unit_t H);
            virtual ~Gradient() noexcept;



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
                broker.ensureLocalCaches( HBytes );

                //--------------------------------------------------------------
                // compute per tile
                //--------------------------------------------------------------
                broker.invoke(pxm, *this, & Gradient:: compute<T> );

                //--------------------------------------------------------------
                // reduction to get max
                //--------------------------------------------------------------
                gmax = broker.maxAs<Type>();
            }

            //! \param lmo local maxima only
            void keepLocalMaxima(Broker &broker, Pixmap<uint8_t> &lmo);




            Vertices       vtx;
            Type           gmax;
            ConstType      zero;
            ConstType      _256;
            const Vertex   zvtx;

        private:
            Y_Disable_Copy_And_Assign(Gradient);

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
                    Vertices::Row   & v_y = vtx(y);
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
                            v_y(x) = Vertex(dx/g,dy/g);
                        }

                    }
                }
            }

            template <typename T> static void LDZ(T &pixel)
            {
                pixel = 0;
            }

            void keepLMO(Tile &tile, Pixmap<uint8_t> &lmo)
            {
                //Type &local_gmin = (tile.as<Type>() = gmax);

                if(gmax<=zero) {
                    Ops::ForEach(tile,lmo,LDZ<uint8_t>);
                    return;
                }

                ConstType       scal = _256/gmax;
                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment          s   = tile[k];
                    const unit_t           y   = s.start.y;
                    const Vertices::Row  & v_y = vtx(y);
                    Row                  & g_y = (*this)(y);
                    Pixmap<uint8_t>::Row & l_y = lmo(y);

                    for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                    {
                        ConstType    g0 = g_y(x);
                        const Vertex u  = v_y(x);
                        const int    dx = (int)floor(u.x+0.5f);
                        const int    dy = (int)floor(u.y+0.5f);

                        // scan forward point
                        {
                            const Type probe = (*this)[y+dy][x+dx];
                            if(probe>g0) goto DROP;
                        }

                        // scan reverse point
                        {
                            const Type probe = (*this)[y-dy][x-dx];
                            if(probe>g0) goto DROP;
                        }

                        // local maxima
                        l_y(x) = std::floor(g0*scal+0.5f);
                        continue;

                    DROP:
                        l_y(x) = zero;
                    }

                }
            }


        };

    }
}

namespace Yttrium
{
    namespace Ink
    {
        Gradient:: Gradient(const unit_t W, const unit_t H) :
        GradMap(W,H),
        vtx(W,H),
        gmax(0),
        zero(gmax),
        _256(256.0f),
        zvtx(zero,zero)
        {

        }

        Gradient:: ~Gradient() noexcept
        {

        }

        void Gradient:: keepLocalMaxima(Broker &broker, Pixmap<uint8_t> &lmo)
        {
            //--------------------------------------------------------------
            // sanity check
            //--------------------------------------------------------------
            assert(gotSameWxH(lmo));


            //--------------------------------------------------------------
            // prepare broker
            //--------------------------------------------------------------
            broker.map(*this);


            //--------------------------------------------------------------
            // compute per tile
            //--------------------------------------------------------------
            broker.invoke(lmo, *this, & Gradient:: keepLMO );
        }

    }

}
#endif


using namespace Yttrium;

#include "y/color/x11.hpp"

Y_UTEST(edges)
{
    Concurrent::Engine parEngine = Concurrent::SIMD::InParallel(0);
    Ink::Broker        broker(parEngine);

    Ink::Formats & fdb = Ink::Formats::Std();

    static const Color::RGBA32 rampColors[] = { Y_Black, Y_Blue, Y_Red, Y_White };
    const Color::Ramp          rampBase("ramp",rampColors,sizeof(rampColors)/sizeof(rampColors[0]));

    if(argc>1)
    {
        const String       imgName = argv[1];
        const Ink::Image   img     = fdb.load(imgName,0);
        Ink::Pixmap<float> gs(img.w,img.h);
        Ink::Ops::Convert(broker,gs,Color::Convert::RGBATo<float>,img);


        fdb.save(img, "img.png", 0);
        fdb.save(broker,Color::Convert::ToRGBA<float>,gs,"gs.png",0);


        Ink::Gradient    grad(img.w,img.h);
#if 0
        grad.of(broker,gs);

        {
            const Color::RampOf<float> ramp(rampBase,0,grad.gmax);
            fdb.save(broker,ramp,grad,"grad.png",0);
        }

        Ink::Pixmap<uint8_t> lmo(img.w,img.h);
        grad.keepLocalMaxima(broker,lmo);

        fdb.save(broker,Color::Convert::ToRGBA<uint8_t>,lmo,"lmo.png",0);
#endif


    }


}
Y_UDONE()


