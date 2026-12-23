#include "y/ink/image/formats.hpp"
#include "y/core/rand.hpp"
#include "y/utest/run.hpp"

#include "y/core/max.hpp"
#include "y/mkl/api/sqrt.hpp"
#include "y/color/conversion.hpp"

#include "y/color/ramp.hpp"
#include "y/ink/ops/convert.hpp"

#include "y/ink/filters.hpp"
#include "y/ink/filter/sobel3.hpp"

namespace Yttrium
{
    namespace Ink
    {



        typedef Pixmap<float> GradMap;


        class Gradient : public GradMap
        {
        public:
            typedef V2D<Type>                    Vertex;
            typedef Pixmap<Vertex>               Vertices;
            typedef Filter<Type>                 FilterType;
            typedef Filters<Type>                FiltersType;
            typedef typename FiltersType::Handle FiltersHandle;

            explicit Gradient(const unit_t W, const unit_t H);
            virtual ~Gradient() noexcept;

            template <typename U>
            inline void of(const Pixmap<U> &pxm, Broker &broker, const FiltersHandle &fh)
            {
                //--------------------------------------------------------------
                // sanity check
                //--------------------------------------------------------------
                assert(gotSameWxH(pxm));


                //--------------------------------------------------------------
                // prepare broker
                //--------------------------------------------------------------
                broker.map(*this);
                broker.ensureLocalCaches( 1000 );

                //--------------------------------------------------------------
                // compute per tile
                //--------------------------------------------------------------
                broker.invoke(pxm, *this, & Gradient:: compute<U>, fh );

                //--------------------------------------------------------------
                // reduction to get max
                //--------------------------------------------------------------
                gmax = broker.maxAs<Type>();
            }


            Vertices  vtx;
            GradMap   lmo;  //!< local maxima only
            Type      gmax; //!< max value
            Type      gmin; //!< min value
            ConstType zero;
            const Vertex zvtx;

        private:
            Y_Disable_Copy_And_Assign(Gradient);

            //! compute gradient and local gmax
            template <typename T>
            inline void compute(Tile &tile, const Pixmap<T> &pxm, const FiltersHandle &fh)
            {
                Type             & local_gmax = (tile.as<Type>() = zero);
                const FilterType & fx         = *(fh->Fx);
                const FilterType & fy         = *(fh->Fy);

                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment     s  = tile[k];
                    const unit_t      y  = s.start.y;
                    Vertices::Row   & v_y = vtx(y);
                    Row             & g_y = (*this)(y);
                    for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                    {
                        ConstType dx  = fx.apply(pxm,x,y);
                        ConstType dy  = fy.apply(pxm,x,y);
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
        lmo(W,H),
        gmax(0),
        gmin(gmax),
        zero(gmax),
        zvtx(zero,zero)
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
        // load image
        const String       imgName = argv[1];
        const Ink::Image   img     = fdb.load(imgName,0);
        fdb.save(img, "img.png", 0);

        // make grayscale
        Ink::Pixmap<float> gs(img.w,img.h);
        Ink::Ops::Convert(broker,gs,Color::Convert::RGBATo<float>,img);
        fdb.save(broker,Color::Convert::ToRGBA<float>,gs,"gs.png",0);


        Ink::Gradient                grad(img.w,img.h);
        Ink::Gradient::FiltersHandle gfh = Ink::Gradient::FiltersType::Create<Ink::Sobel3>("sobel3");
        grad.of(gs,broker,gfh);

        {
            const Color::RampOf<float> ramp(rampBase,0,grad.gmax);
            fdb.save(broker,ramp,grad,"grad.png",0);
        }

#if 0
        Ink::Pixmap<uint8_t> lmo(img.w,img.h);
        grad.keepLocalMaxima(broker,lmo);

        fdb.save(broker,Color::Convert::ToRGBA<uint8_t>,lmo,"lmo.png",0);
#endif


    }


}
Y_UDONE()


