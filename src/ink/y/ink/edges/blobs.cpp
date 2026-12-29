
#include "y/ink/edges/blobs.hpp"
#include "y/pointer/auto.hpp"
#include "y/ink/ops/for-each.hpp"

namespace Yttrium
{
    namespace Ink
    {
        Blobs:: ~Blobs() noexcept
        {
        }

        Blobs:: Blobs() : Blob::List(), pcache()
        {
            
        }



        void Blobs:: operator()(Broker          & broker,
                                Pixmap<size_t>  & idxmap,
                                const Region    & region,
                                Pixmap<uint8_t> & pixmap)
        {
            //__________________________________________________________________
            //
            //
            // initialize
            //
            //__________________________________________________________________
            release();

            assert(0==size);
            assert( region.isValid() );
            assert( idxmap.gotSameDimensionsThan(pixmap) );
            assert( idxmap.contains(region) );

            idxmap.ld(broker,size);

            //__________________________________________________________________
            //
            //
            // probe region
            //
            //__________________________________________________________________
            for(unit_t j=region.lower.y;j<=region.upper.y;++j)
            {
                Pixmap<size_t>::Row        & idxrow = idxmap(j);
                const Pixmap<uint8_t>::Row & pixrow = pixmap(j);

                for(unit_t i=region.lower.x;i<=region.upper.x;++i)
                {
                    if( 0 == idxrow(i) && 0 != pixrow(i) )
                    {
                        Blob * const blob = Blob::Build(size+1,pcache,idxmap,Point(i,j),pixmap);
                        if(blob) pushTail(blob);
                    }
                }
            }

        }

    }


}
