#include "y/ink/edges/gradient.hpp"
#include "y/mkl/numeric.hpp"
#include "y/ink/ops/for-each.hpp"
#include "y/ink/histogram/otsu.hpp"
#include <cstring>
#include "y/stream/libc/output.hpp"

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
            //------------------------------------------------------------------
            //
            // apply and collect local memory
            //
            //------------------------------------------------------------------
            broker.invoke(lmo, *this, & Gradient::keepLMO );

            //------------------------------------------------------------------
            //
            // initialize global memory
            //
            //------------------------------------------------------------------
            H.ldz();
            
            //------------------------------------------------------------------
            //
            // gather global memory
            //
            //------------------------------------------------------------------
            for(size_t i=broker->size();i>0;--i)
            {
                const Tile &tile = broker[i];
                H.merge( static_cast<const freq_t*>(tile.entry) );

            }

            return Otsu::Threshold(H);
        }

        void Gradient:: keepLMO(Tile &tile, LMO_Map &lmo)
        {
            //------------------------------------------------------------------
            //
            // sanity check
            //
            //------------------------------------------------------------------
            assert(tile.entry);
            assert(tile.bytes>=Histogram::MemoryForBins);

            //------------------------------------------------------------------
            //
            // initialize local memory
            //
            //------------------------------------------------------------------
            freq_t * const freq = static_cast<freq_t*>(tile.entry);


            memset(freq,0,Histogram::MemoryForBins);

            if(gmax<=zero) {
                Ops::ForEach(tile,lmo,LDZ<LMO_Map::Type>);
                return;
            }

            //------------------------------------------------------------------
            //
            // collect local maxima, fill histogram and update region
            //
            //------------------------------------------------------------------
            const Type      scal = _256/gmax;
            const GradMap & self = *this;
            for(unit_t k=tile.span;k>0;--k)
            {
                const Segment          s   = tile[k];
                const unit_t           y   = s.start.y;
                const Vertices::Row  & v_y = vtx(y);
                const Row            & g_y = self(y);
                Pixmap<uint8_t>::Row & l_y = lmo(y);

                for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                {
                    ConstType    g0 = g_y(x);
                    const Vertex u  = v_y(x);
                    const int    dx = (int)floor(u.x+half);
                    const int    dy = (int)floor(u.y+half);

                    // scan forward point
                    {
                        const Type probe = self[y+dy][x+dx];
                        if(probe>=g0) goto DROP;
                    }

                    // scan reverse point
                    {
                        const Type probe = self[y-dy][x-dx];
                        if(probe>=g0) goto DROP;
                    }

                    assert(g0>0);
                    assert(g0>self[y+dy][x+dx]);
                    assert(g0>self[y-dy][x-dx]);


                    // local maxima found : register value and histogram count
                    ++freq[l_y(x)=(uint8_t) std::floor(g0*scal+half)];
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

            //------------------------------------------------------------------
            //
            // initialize region
            //
            //------------------------------------------------------------------
            assert(tile.entry);
            assert(tile.bytes>=sizeof(Region));

            Region &reg = *static_cast<Region*>(tile.entry);
            reg.setEmptyFrom(lmo);

            //------------------------------------------------------------------
            //
            // loop over tile
            //
            //------------------------------------------------------------------
            for(unit_t k=tile.span;k>0;--k)
            {
                const Segment          s   = tile[k];
                const unit_t           y   = s.start.y;
                Pixmap<uint8_t>::Row & l_y = lmo(y);
                for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                {
                    uint8_t & value = l_y(x);
                    if(value<lower) { value = None; continue; }
                    if(value<upper) { value = Weak; goto UPDATE_REGION; }
                    value = Full;
                UPDATE_REGION:
                    reg << Point(x,y);
                }
            }
        }


        Region Gradient:: threshold(Broker      & broker,
                                  LMO_Map     & lmo,
                                  const uint8_t lower,
                                  const uint8_t upper)
        {
            //------------------------------------------------------------------
            //
            // loop over tiles
            //
            //------------------------------------------------------------------
            assert(lower<=upper);
            broker.map(lmo);
            broker.invoke(lmo, *this, & Gradient::codeLMO, lower, upper);

            //------------------------------------------------------------------
            //
            // build global search region
            //
            //------------------------------------------------------------------
            Region region;
            region.setEmptyFrom(lmo);
            for(size_t i=broker->size();i>0;--i)
            {
                const Tile &tile = broker[i];
                const Region &reg = *static_cast<const Region*>(tile.entry);
                region << reg;
            }

            return region;
        }


        

    }

}
