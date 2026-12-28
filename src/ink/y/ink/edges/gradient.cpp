#include "y/ink/edges/gradient.hpp"
#include "y/mkl/numeric.hpp"
#include "y/ink/ops/for-each.hpp"
#include "y/ink/histogram/otsu.hpp"
#include <cstring>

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
        zero(gmax),
        half(MKL::Numeric<Type>::HALF),
        _256(256),
        zvtx(zero,zero)
        {
        }


        uint8_t Gradient:: keepLocalMaxima(Broker    & broker,
                                           LMO_Map   & lmo,
                                           Histogram & H)
        {
            H.ldz();
            broker.invoke(lmo, *this, & Gradient::keepLMO );

            Point lo,up;
            lo = lmo.getUpper();

            for(size_t i=broker->size();i>0;--i)
            {
                const Tile &tile = broker[i];
                H.merge( static_cast<const freq_t*>(tile.entry) );
                const Point  &  myLo = * Hide::Cast<Point>(tile.entry,Histogram::SizeOfBins);
                const Point  &  myUp = * ((&myLo)+1);
                std::cerr << "@" << tile << std::endl;
                std::cerr << "\tmyLo=" << myLo << std::endl;
                std::cerr << "\tmyUp=" << myUp << std::endl;
                lo = Point::MinOf(lo,myLo);
                up = Point::MaxOf(up,myUp);

            }
            std::cerr << "lo=" << lo << std::endl;
            std::cerr << "up=" << up << std::endl;

            return Otsu::Threshold(H);
        }

        void Gradient:: keepLMO(Tile &tile, LMO_Map &lmo)
        {
            assert(tile.entry);
            assert(tile.bytes>=WorkMemory);

            freq_t * const freq = static_cast<freq_t*>(tile.entry);
            Point  &       myLo = * Hide::Cast<Point>(tile.entry,Histogram::SizeOfBins);
            Point  &       myUp = * ((&myLo)+1);

            memset(freq,0,WorkMemory);
            assert(0==myUp.x);
            assert(0==myUp.y);
            myLo = lmo.getUpper();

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

                    assert(g0>0);


                    // local maxima found
                    ++freq[l_y(x) = (uint8_t) std::floor(g0*scal+half)];

                    InSituMin(myLo.x,x);
                    InSituMin(myLo.y,y);
                    
                    InSituMax(myUp.x,x);
                    InSituMax(myUp.y,y);

                    continue;

                DROP:
                    l_y(x) = zero;
                }

            }
        }


        void Gradient:: codeLMO(Tile          & tile,
                                LMO_Map       & lmo,
                                const uint8_t & lower,
                                const uint8_t & upper)
        {
            for(unit_t k=tile.span;k>0;--k)
            {
                const Segment          s   = tile[k];
                const unit_t           y   = s.start.y;
                Pixmap<uint8_t>::Row & l_y = lmo(y);
                for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                {
                    uint8_t & value = l_y(x);
                    if(value<lower) { value = None; continue; }
                    if(value<upper) { value = Weak; continue; }
                    value = Full;
                }
            }
        }


        void Gradient:: threshold(Broker      & broker,
                                  LMO_Map     & lmo,
                                  const uint8_t lower,
                                  const uint8_t upper)
        {
            assert(lower<=upper);
            broker.map(lmo);
            broker.invoke(lmo, *this, & Gradient::codeLMO, lower, upper);
        }


        

    }

}
