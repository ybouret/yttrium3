#include "y/object/light.hpp"
#include "y/core/list/cxx.hpp"
#include "y/core/pool/cxx.hpp"
#include "y/ostream-proto.hpp"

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
            Y_OSTREAM_PROTO(Bead);

            void     free() noexcept;

            bool   sanity() const noexcept;
            bool   append(const char C) noexcept;
            size_t append(const void * entry, const size_t bytes) noexcept;

            bool   isWritable() const noexcept;
            bool   isReadable() const noexcept;

            char * const       base;
            char *             wptr;
            const char *       rptr;
            const char * const last;
            Bead *             next;
            Bead *             prev;
            const unsigned     shft;

        private:
            Y_Disable_Copy_And_Assign(Bead);
        };



    }
}


#include "y/memory/allocator/archon.hpp"
#include <cstring>
#include "y/format/hexadecimal.hpp"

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
            if(rptr<base) return false;
            if(rptr>wptr) return false;
            return true;
        }

        Bead:: Bead(const unsigned blockShift) :
        LightObject(),
        base( BeadAlloc(blockShift) ),
        wptr( base ),
        rptr( base ),
        last( base + (One << blockShift) ),
        next(0),
        prev(0),
        shft( blockShift )
        {

        }

        void Bead:: free() noexcept
        {
            rptr = wptr = base;
            memset(base,0,last-base);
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

        std::ostream & operator<<(std::ostream &os, const Bead &bead)
        {
            for(const char *p=bead.rptr;p<bead.wptr;++p)
            {
                Hexadecimal h(*p);
                os << h.c_str() + 2;
            }
            return os;
        }


        bool Bead:: isWritable() const noexcept
        {
            assert(sanity());
            return wptr<last;
        }

    }

}




#include "y/type/proxy.hpp"
#include "y/ability/collectable.hpp"
#include "y/ability/recyclable.hpp"

namespace Yttrium
{
    namespace Memory
    {

        class Beads :
        public Proxy<const Bead::List>,
        public Recyclable
        {
        public:
            explicit Beads(const unsigned beadBlockShift) noexcept;
            virtual ~Beads() noexcept;
            Y_OSTREAM_PROTO(Beads);


            virtual void free() noexcept;

            void append(const char);
            void append(void * const, const size_t);

            const unsigned blockShift;

        private:
            Bead::List     list;     //!< current   list
            Bead::Pool     pool;     //!< available pool
            Bead *         pushed(); //!< newly pushed, from pool or new
            Bead *         tail();   //!< check writable tail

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

        Bead * Beads:: pushed()
        {
            return list.pushTail( pool.size > 0 ? pool.query() : new Bead(blockShift) );
        }

        Bead * Beads:: tail()
        {
            Bead * const bead = list.tail;
            if(0!=bead && bead->isWritable() )
            {
                return bead;
            }
            else
                return pushed();
        }

        void Beads:: append(const char C)
        {
            *(tail()->wptr++) = C;
        }

        void Beads:: free() noexcept
        {
            while(list.size)
                pool.store( list.popTail() )->free();
        }

        void Beads:: append(void * const entry, const size_t bytes)
        {
            assert( !(0==entry&&bytes>0) );
            const char * p = static_cast<const char *>(entry);
            size_t       n = bytes; if(n<=0) return;
            Bead *       b = tail();
            while(true)
            {
                assert(b); assert(b->isWritable());
                const size_t na = b->append(p,n); assert(na>0);
                if( (n -= na) <= 0) return;
                assert(!b->isWritable());
                p += na;
                b = pushed();
            }
        }

        std::ostream & operator<<(std::ostream &os, const Beads &beads)
        {
            for(const Bead *b=beads->head;b;b=b->next)
                os << *b;
            return os;
        }

    }

}


#include "y/utest/run.hpp"

#include "y/core/rand.hpp"
#include "y/random/fill.hpp"

using namespace Yttrium;

Y_UTEST(memory_beads)
{
    Core::Rand ran;
    Y_SIZEOF(Memory::Bead);
    Y_PRINTV(Memory::Bead::MinBlockShift);
    Y_PRINTV(Memory::Bead::MaxBlockShift);

    Memory::Beads beads(4);
    uint8_t       chunk[50];
    Random::Fill(ran,chunk,sizeof(chunk));

    Hexadecimal::Display(std::cerr,chunk,sizeof(chunk)) << std::endl;

    beads.append('y');
    std::cerr << beads << std::endl;
    beads.append(chunk,sizeof(chunk));
    std::cerr << beads << std::endl;





}
Y_UDONE()

