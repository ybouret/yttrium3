#include "y/memory/bead.hpp"
#include "y/memory/allocator/archon.hpp"
#include "y/format/hexadecimal.hpp"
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
            memset(base,0,(size_t)(last-base));
        }

        void Bead:: restart() noexcept
        {
            rptr = base;
            assert(sanity());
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

        size_t Bead:: append(const void * const entry, const size_t bytes) noexcept
        {
            assert( !(0==entry && bytes>0) );
            assert( sanity() );
            const size_t available = (size_t)(last-wptr);
            if(available>=bytes)
            {
                memmove(wptr,entry,bytes);
                wptr += bytes;
                assert( sanity() );
                return bytes;
            }
            else
            {
                memmove(wptr,entry,available);
                wptr = (char*) last;
                assert( sanity() );
                return available;
            }
        }

        std::ostream & operator<<(std::ostream &os, const Bead &bead)
        {
            for(const char *p=bead.rptr;p<bead.wptr;++p)
            {
                const Hexadecimal h(*p);
                os << h.c_str() + 2;
            }
            return os;
        }


        bool Bead:: isWritable() const noexcept
        {
            assert(sanity());
            return wptr<last;
        }

        bool Bead:: isReadable() const noexcept
        {
            assert(sanity());
            return rptr<wptr;
        }


        size_t Bead:: written()  const noexcept
        {
            assert( sanity() );
            return (size_t)(wptr - base);
        }

        size_t Bead:: readable() const noexcept
        {
            assert( sanity() );
            return (size_t)(wptr-rptr);
        }

        size_t Bead:: writable() const noexcept
        {
            assert( sanity() );
            return (size_t)(last-wptr);
        }
        
        bool Bead:: pickup(char &C) noexcept
        {
            assert(sanity());
            if(rptr<wptr)
            {
                C = *(rptr++);
                return true;
            }
            else
                return false;
        }


        size_t Bead:: pickup(void * const entry, const size_t bytes) noexcept
        {
            assert( sanity() );
            assert( !(0==entry && bytes>0) );
            const size_t available = (size_t)(wptr-rptr);
            if(available>=bytes)
            {
                memmove(entry,rptr,bytes);
                rptr += bytes;
                return bytes;
            }
            else
            {
                memmove(entry,rptr,available);
                rptr = wptr;
                return available;
            }
        }


        bool   Bead:: unread(const char C) noexcept
        {
            assert(sanity());
            if(rptr>base)
            {
                Coerce(*(--rptr)) = C;
                return true;
            }
            else
            {
                return false;
            }
        }

    }

}

#include "y/hashing/function.hpp"

namespace Yttrium
{
    namespace Memory
    {

        void Bead:: update(Hashing::Function &H)  const noexcept
        {
            H.run(base,(size_t)(wptr-base));
        }


    }

}

