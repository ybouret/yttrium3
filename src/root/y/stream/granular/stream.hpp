//! \file

#ifndef Y_Granular_Stream_Included
#define Y_Granular_Stream_Included 1

#include "y/memory/beads.hpp"
#include "y/pointer/arc.hpp"

namespace Yttrium
{
    class GranularStream : public ArcPtr<Memory::Beads>
    {
    public:
        GranularStream(const unsigned &);
        GranularStream(const ArcPtr<Memory::Beads> &) noexcept;
        GranularStream(const GranularStream &) noexcept;
        virtual ~GranularStream() noexcept;

    private:
        Y_Disable_Assign(GranularStream);
    };

}

#endif // !Y_Granular_Stream_Included

