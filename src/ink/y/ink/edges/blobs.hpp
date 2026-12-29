
//! \file

#ifndef Y_Ink_Edges_Blobs_Included
#define Y_Ink_Edges_Blobs_Included 1

#include "y/ink/edges/blob.hpp"
#include "y/ink/region.hpp"

namespace Yttrium
{
    namespace Ink
    {

        class Blobs : public Blob::List
        {
        public:
            explicit Blobs();
            virtual ~Blobs() noexcept;

            void operator()(Broker                & broker,
                            Pixmap<size_t>        & idxmap,
                            const Region          & region,
                            const Pixmap<uint8_t> & pixmap);

            PCache pcache;

        private:
            Y_Disable_Copy_And_Assign(Blobs);
        };

    }


}

#endif // !Y_Ink_Edges_Blobs_Included

