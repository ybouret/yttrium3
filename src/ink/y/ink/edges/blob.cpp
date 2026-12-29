
#include "y/ink/edges/blob.hpp"
#include "y/pointer/auto.hpp"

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
                            const Pixmap<uint8_t> & pixmap)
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
            std::cerr << "blob#" << blob->indx << " is created..." << std::endl;

            //------------------------------------------------------------------
            //
            //
            // initialize stack with marked point
            //
            //
            //------------------------------------------------------------------
            idxmap(origin) = blobid;
            Points stack(pcache);
            stack << origin;
            *blob << origin;

            while( stack.size() )
            {
                //--------------------------------------------------------------
                //
                // get used point
                //
                //--------------------------------------------------------------
                const Point used = stack.pullHead();
                assert( idxmap.contains(used)  );
                assert( blobid == idxmap(used) );
                assert( 0      != pixmap(used) );

                //--------------------------------------------------------------
                //
                // check points around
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
                    if(0!=pixmap(probe))
                    {
                        stack << probe;
                        *blob << probe;
                        idx = blobid;
                    }


                }

            }

            std::cerr << "#blob=" << blob->size() << std::endl;

            return blob.yield();
        }

    }

}

