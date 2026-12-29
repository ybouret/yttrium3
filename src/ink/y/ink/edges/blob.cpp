
#include "y/ink/edges/blob.hpp"
#include "y/pointer/auto.hpp"
#include "y/format/hexadecimal.hpp"

namespace Yttrium
{
    namespace Ink
    {

        Blob:: ~Blob() noexcept
        {
        }


        Blob:: Blob(const size_t id, const PCache &pc) noexcept :
        Object(),
        Points(pc),
        indx(id),
        next(0),
        prev(0)
        {
            assert(indx>0);
        }

        const Point Blob:: Delta[8] =
        {
            Point(1,0),
            Point(-1,0),
            Point(0,1),
            Point(0,-1),

            Point(1,1),
            Point(1,-1),
            Point(-1,-1),
            Point(-1,1)
        };



        Blob * Blob:: Build(const size_t            blobid,
                            const PCache          & pcache,
                            IdxMap                & idxmap,
                            const Point             origin,
                            Pixmap<uint8_t>       & pixmap)
        {
            //------------------------------------------------------------------
            //
            //
            // sanity check
            //
            //
            //------------------------------------------------------------------
            assert( idxmap.gotSameDimensionsThan(pixmap) );
            assert( idxmap.contains(origin) );
            assert( 0 == idxmap(origin) );
            assert( 0 != pixmap(origin) );
            
            //------------------------------------------------------------------
            //
            //
            // initialize blob
            //
            //
            //------------------------------------------------------------------
            AutoPtr<Blob> blob = new Blob(blobid,pcache);
            
            //------------------------------------------------------------------
            //
            //
            // initialize stack with marked point
            //
            //
            //------------------------------------------------------------------
            Points  stack(pcache);

            idxmap(origin) = blobid;
            stack << origin;
            *blob << origin;
            uint8_t flags = pixmap(origin);

            while( stack.size() )
            {
                //--------------------------------------------------------------
                //
                // get used point from stack
                //
                //--------------------------------------------------------------
                const Point used = stack.pullHead();
                assert( idxmap.contains(used)  );
                assert( blobid == idxmap(used) );
                assert( 0      != pixmap(used) );

                //--------------------------------------------------------------
                //
                // check points around used point
                //
                //--------------------------------------------------------------
                for(unsigned i=0;i<Scans;++i)
                {
                    //----------------------------------------------------------
                    // Build probe
                    //----------------------------------------------------------
                    const Point probe = used + Delta[i];

                    //----------------------------------------------------------
                    // Check probe within pixmap
                    //----------------------------------------------------------
                    if( !idxmap.contains(probe) )
                        continue; // out of bounds

                    //----------------------------------------------------------
                    // check index at probe
                    //----------------------------------------------------------
                    size_t &idx = idxmap(probe);
                    if(0!=idx) {
                        // already used
                        assert(idx==blobid);
                        assert(0!=pixmap(probe));
                        continue;
                    }

                    //----------------------------------------------------------
                    // check if point belongs to blob
                    //----------------------------------------------------------
                    assert(0==idx);
                    const uint8_t pixel = pixmap(probe);
                    if(pixel)
                    {
                        stack << probe;
                        *blob << probe;
                        idx     = blobid;
                        flags  |= pixel;
                    }


                }

            }

            //------------------------------------------------------------------
            //
            //
            // Finalize according to flags
            //
            //
            //------------------------------------------------------------------
            if(Full==flags)
            {
                //--------------------------------------------------------------
                //
                // keep all block
                //
                //--------------------------------------------------------------
                for(const PNode *node = (*blob)->head;node;node=node->next)
                    pixmap(**node) = Full;
                return blob.yield();
            }
            else
            {
                //--------------------------------------------------------------
                //
                //
                //
                //--------------------------------------------------------------
                for(const PNode *node = (*blob)->head;node;node=node->next)
                {
                    const Point p = **node;
                    idxmap(p) = 0;
                    pixmap(p) = 0;
                }
                return 0;
            }

        }

    }

}

