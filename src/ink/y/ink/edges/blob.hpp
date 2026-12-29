//! \file

#ifndef Y_Ink_Edges_Blob_Included
#define Y_Ink_Edges_Blob_Included 1

#include "y/ink/pixmap.hpp"
#include "y/ink/image/points.hpp"
#include "y/core/list/cxx.hpp"
#include "y/ink/edges/core.hpp"

namespace Yttrium
{
    namespace Ink
    {

        typedef Pixmap<size_t> IdxMap;

        class Blob : public Object, public Points, public CoreEdges
        {
        public:
            typedef CxxListOf<Blob> List;
            static const unsigned   Scans = 8;
            static const Point      Delta[Scans];

            explicit Blob(const size_t  id,
                          const PCache &pc) noexcept;
            virtual ~Blob() noexcept;

            static Blob * Build(const size_t      blobid,
                                const PCache    & pcache,
                                IdxMap          & idxmap,
                                const Point       origin,
                                Pixmap<uint8_t> & pixmap);

            const size_t indx;
            Blob        *next;
            Blob        *prev;
            
        private:
            Y_Disable_Copy_And_Assign(Blob);
        };

    }

}


#endif // !Y_Ink_Edges_Blob_Included
