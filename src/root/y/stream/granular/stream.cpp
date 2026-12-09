#include "y/stream/granular/stream.hpp"

namespace Yttrium
{

    GranularStream:: GranularStream(const unsigned &blockShift) :
    ArcPtr<Memory::Beads>( new Memory::Beads(blockShift) )
    {

    }

    GranularStream:: GranularStream(const ArcPtr<Memory::Beads> &shared) noexcept :
    ArcPtr<Memory::Beads>(shared)
    {
    }

    GranularStream:: GranularStream(const GranularStream &other) noexcept :
    ArcPtr<Memory::Beads>(other)
    {
    }



    GranularStream:: ~GranularStream() noexcept
    {

    }
}
