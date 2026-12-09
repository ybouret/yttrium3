//! \file

#ifndef Y_Granular_Stream_Included
#define Y_Granular_Stream_Included 1

#include "y/memory/beads.hpp"
#include "y/pointer/arc.hpp"

namespace Yttrium
{
    //__________________________________________________________________________
    //
    //
    //
    //! Granular Stream : Shared Memory Beads
    //
    //
    //__________________________________________________________________________
    class GranularStream : public ArcPtr<Memory::Beads>
    {
    public:
        GranularStream(const unsigned &);                       //!< setup from blockShift
        GranularStream(const ArcPtr<Memory::Beads> &) noexcept; //!< setup from existing Beads
        GranularStream(const GranularStream &)        noexcept; //!< shared copy
        virtual ~GranularStream()                     noexcept; //!< cleanup

    private:
        Y_Disable_Assign(GranularStream); //!< discarded
    };

}

#endif // !Y_Granular_Stream_Included

