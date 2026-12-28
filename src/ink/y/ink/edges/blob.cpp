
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


        namespace
        {
            static inline
            void Scan(Blob                    & blob,
                      const Point             & origin,
                      Points &                  stack,
                      IdxMap                &   idxmap,
                      const Pixmap<uint8_t> &   pixmap)
            {
                assert( idxmap.gotSameDimensionsThan(pixmap) );
                assert( idxmap.contains(origin) );

                const size_t blobid = blob.indx;
                for(unsigned i=0;i<Blob::Scans;++i)
                {
                    const Point p = origin + Blob::Delta[i];

                    // check in area
                    if(!idxmap.contains(p))
                        continue;

                    // check unused
                    size_t &id = idxmap(p);
                    if(0!=id)
                    {
                        assert(blobid==idxmap(p));
                        assert(0!=pixmap(p));
                        continue;
                    }

                    blob << p;
                    id = blobid;

                }
            }
        }

        Blob * Blob:: Build(const size_t            blobid,
                            const PCache          & pcache,
                            IdxMap                & idxmap,
                            const Point             origin,
                            const Pixmap<uint8_t> & pixmap)
        {

            // sanity check
            assert( idxmap.gotSameDimensionsThan(pixmap) );
            assert( idxmap.contains(origin) );
            assert( 0 == idxmap(origin) );
            assert( 0 != pixmap(origin) );

            // initialize blob
            AutoPtr<Blob> blob = new Blob(blobid,pcache);
            std::cerr << "blob#" << blob->indx << " is created..." << std::endl;

            // initialize stack with marked blob
            idxmap(origin) = blobid;
            Points stack(pcache);
            stack << origin;

            while( stack.size() )
            {
                const Point guess = stack.pullHead();
                assert( blobid == idxmap(guess) );
                assert( 0      != pixmap(guess) );
                Scan(*blob,guess,stack,idxmap,pixmap);
                break;
            }

            

            return blob.yield();
        }

    }

}

