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

            bool   sanity() const noexcept;
            bool   append(const char C) noexcept;
            size_t append(const void * entry, const size_t bytes) noexcept;

            char * const       base;
            char *             wptr;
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
#include <cstring>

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


        bool Bead:: sanity() const noexcept
        {
            if(wptr<base) return false;
            if(wptr>last) return false;
            return true;
        }

        Bead:: Bead(const unsigned blockShift) :
        LightObject(),
        base( BeadAlloc(blockShift) ),
        wptr( base ),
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

        bool Bead:: append(const char C) noexcept
        {
            assert( sanity() );
            if(wptr<last)
            {
                *(wptr++) = C;
                assert( sanity() );
                return true;
            }
            else
            {
                return false;
            }
        }

        size_t Bead:: append(const void * entry, const size_t bytes) noexcept
        {
            assert( !(0==entry && bytes>0) );
            assert( sanity() );
            const size_t avail = last-wptr;
            if(avail>=bytes)
            {
                memmove(wptr,entry,bytes);
                wptr += bytes;
                assert( sanity() );
                return bytes;
            }
            else
            {
                memmove(wptr,entry,avail);
                wptr = (char*) last;
                assert( sanity() );
                return avail;
            }
        }


    }

}




#include "y/type/proxy.hpp"

namespace Yttrium
{
    namespace Memory
    {

        class Beads : public Proxy<const Bead::List>
        {
        public:
            explicit Beads(const unsigned beadBlockShift) noexcept;
            virtual ~Beads() noexcept;

            const unsigned blockShift;

        private:
            Bead::List     list;
            Bead::Pool     pool;
        private:
            Y_Disable_Copy_And_Assign(Beads);
            Y_Proxy_Decl();
        };

    }

}

#include "y/core/clamp.hpp"

namespace Yttrium
{
    namespace Memory
    {
        Y_Proxy_Impl(Beads,list)

        Beads:: ~Beads() noexcept
        {
        }

        Beads:: Beads(const unsigned beadBlockShift) noexcept :
        blockShift( Clamp(Bead::MinBlockShift,beadBlockShift,Bead::MaxBlockShift) ),
        list(),
        pool()
        {
        }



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

