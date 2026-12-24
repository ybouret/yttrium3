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
#include "y/ink/filter/sobel5.hpp"
#include "y/ink/filter/sobel7.hpp"

#include "y/ink/histogram.hpp"
#include "y/mkl/numeric.hpp"
#include <cstring>

namespace Yttrium
{
    namespace Ink
    {



        typedef Pixmap<float>   GradMap;
        typedef Pixmap<uint8_t> LMO_Map;

        class Gradient : public GradMap
        {
        public:
            typedef V2D<Type>                    Vertex;
            typedef Pixmap<Vertex>               Vertices;
            typedef Filter<Type>                 FilterType;
            typedef Filters<Type>                FiltersType;
            typedef typename FiltersType::Handle FiltersHandle;
            typedef Histogram::freq_t            freq_t;


            explicit Gradient(const unit_t W, const unit_t H);
            virtual ~Gradient() noexcept;

            template <typename U>
            inline void of(const Pixmap<U>     & pxm,
                           Broker              & broker,
                           const FiltersHandle & fh)
            {
                //--------------------------------------------------------------
                // sanity check
                //--------------------------------------------------------------
                assert(gotSameDimensionsThan(pxm));


                //--------------------------------------------------------------
                // prepare broker
                //--------------------------------------------------------------
                broker.map(*this);
                broker.ensureLocalCaches( Histogram::SizeOfBins );

                //--------------------------------------------------------------
                // compute per tile
                //--------------------------------------------------------------
                broker.invoke(pxm, *this, & Gradient:: compute<U>, fh );

                //--------------------------------------------------------------
                // reduction to get max
                //--------------------------------------------------------------
                gmax = broker.maxAs<Type>();
            }

            void keepLocalMaxima(Broker          & roker,
                                 Pixmap<uint8_t> & lmo,
                                 Histogram       & H);



            Vertices        vtx;  //!< gradient direction
            Type            gmax; //!< max gradient value
            Type            gmin; //!< min gradient value
            ConstType       zero;
            ConstType       half;
            ConstType       _256;
            const Vertex    zvtx;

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
                    const Segment     s   = tile[k];
                    const unit_t      y   = s.start.y;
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

            template <typename T> static void LDZ(T &pixel) { pixel = 0; }

            void keepLMO(Tile &tile, LMO_Map &lmo);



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
        gmax(0),
        gmin(gmax),
        zero(gmax),
        half(MKL::Numeric<Type>::HALF),
        _256(256),
        zvtx(zero,zero)
        {
        }


        void Gradient:: keepLocalMaxima(Broker    & broker,
                                        LMO_Map   & lmo,
                                        Histogram & H)
        {
            H.ldz();
            broker.invoke(lmo, *this, & Gradient::keepLMO );
            for(size_t i=broker->size();i>0;--i)
                H.merge( static_cast<const freq_t*>(broker.sub(i).entry) );
        }

        void Gradient:: keepLMO(Tile &tile, LMO_Map &lmo)
        {
            assert(tile.entry);
            assert(tile.bytes>=Histogram::SizeOfBins);
            freq_t * const freq = static_cast<freq_t*>(tile.entry);
            memset(freq,0,Histogram::SizeOfBins);

            if(gmax<=zero) {
                Ops::ForEach(tile,lmo,LDZ<LMO_Map::Type>);
                return;
            }

            const Type scal = _256/gmax;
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
                    const int    dx = (int)floor(u.x+half);
                    const int    dy = (int)floor(u.y+half);

                    // scan forward point
                    {
                        const Type probe = (*this)[y+dy][x+dx];
                        if(probe>=g0) goto DROP;
                    }

                    // scan reverse point
                    {
                        const Type probe = (*this)[y-dy][x-dx];
                        if(probe>=g0) goto DROP;
                    }

                    // local maxima
                    ++freq[l_y(x) = (uint8_t) std::floor(g0*scal+half)];
                    continue;

                DROP:
                    l_y(x) = zero;
                }

            }
        }


    }

}


using namespace Yttrium;

#include "y/color/x11.hpp"
#include "y/stream/libc/output.hpp"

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
        Ink::Gradient::FiltersHandle gfh3 = Ink::Gradient::FiltersType::Create<Ink::Sobel3>("sobel3");
        Ink::Gradient::FiltersHandle gfh5 = Ink::Gradient::FiltersType::Create<Ink::Sobel5>("sobel5");

        grad.of(gs,broker,gfh5);

        {
            const Color::RampOf<float> ramp(rampBase,0,grad.gmax);
            fdb.save(broker,ramp,grad,"grad.png",0);
        }

        Ink::LMO_Map   lmo(img.w,img.h);
        Ink::Histogram H;
        grad.keepLocalMaxima(broker,lmo,H);

        fdb.save(broker,Color::Convert::ToRGBA<uint8_t>,lmo,"lmo.png",0);
        {
            OutputFile fp("hist.txt");
            H.save(fp);
        }

    }


}
Y_UDONE()


