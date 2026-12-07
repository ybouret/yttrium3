#include "y/object/light.hpp"
#include "y/core/list/cxx.hpp"
#include "y/core/pool/cxx.hpp"


namespace Yttrium
{
    namespace Memory
    {

        class Bead : public LightObject
        {
        public:
            static const size_t     One = 1;
            static const unsigned   MinBlockShift;
            static const unsigned   MaxBlockShift;
            typedef CxxListOf<Bead> List;
            typedef CxxPoolOf<Bead> Pool;


            explicit Bead(const unsigned blockShift);
            virtual ~Bead() noexcept;

            char * const       base;
            const char * const last;

            Bead * next;
            Bead * prev;
            const unsigned     shft;

        private:
            Y_Disable_Copy_And_Assign(Bead);
        };



    }
}


#include "y/memory/allocator/archon.hpp"

namespace Yttrium
{
    namespace Memory
    {
        const unsigned Bead::MinBlockShift = Archon::MinBlockShift;
        const unsigned Bead::MaxBlockShift = Archon::MaxBlockShift;

        static inline
        char * BeadAlloc(const unsigned blockShift)
        {
            static Archon & archon = Archon::Instance();
            return static_cast<char *>(archon.acquireBlock(blockShift));
        }


        Bead:: Bead(const unsigned blockShift) :
        LightObject(),
        base( BeadAlloc(blockShift) ),
        last( base + (One << blockShift) ),
        next(0),
        prev(0),
        shft( blockShift )
        {

        }

        Bead:: ~Bead() noexcept
        {
            static Archon & archon = Archon::Location();
            archon.releaseBlock(base,shft);
        }


    }

}


namespace Yttrium
{
    namespace Memory
    {



    }

}



#include "y/utest/run.hpp"

using namespace Yttrium;

Y_UTEST(memory_beads)
{
    Y_SIZEOF(Memory::Bead);
    Y_PRINTV(Memory::Bead::MinBlockShift);
    Y_PRINTV(Memory::Bead::MaxBlockShift);

    Memory::Bead::List beads;
    beads.pushTail( new Memory::Bead(4) );



}
Y_UDONE()

