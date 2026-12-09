#include "y/memory/beads.hpp"
#include "y/core/clamp.hpp"

#include "y/core/list/to-pool.hpp"
#include "y/core/pool/to-list.hpp"

#include "y/exception.hpp"
#include "y/ascii/printable.hpp"
#include "y/memory/buffer/ro.hpp"

#include <cstring>

namespace Yttrium
{
    namespace Memory
    {
        Y_Proxy_Impl(Beads,list)

        Beads:: ~Beads() noexcept
        {
        }

        Beads:: Beads(const unsigned beadBlockShift)  :
        CountedObject(),
        Proxy<const Bead::List>(),
        Recyclable(),
        Collectable(),
        blockShift( Clamp(Bead::MinBlockShift,beadBlockShift,Bead::MaxBlockShift) ),
        list(),
        reading( list.pushTail( new Bead(blockShift)) ),
        pool()
        {
            assert(list.head == reading);
        }

        Bead * Beads:: pushed()
        {
            return list.pushTail( pool.size > 0 ? pool.query() : new Bead(blockShift) );
        }

        Bead * Beads:: tail()
        {
            assert(0!=list.tail);
            Bead * const bead = list.tail;
            if(bead->isWritable() )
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

        void Beads:: restart() noexcept
        {
            for(Bead *bead=list.head;bead;bead=bead->next)
                bead->restart();
            reading = list.head;
        }

        void Beads:: free() noexcept
        {
            assert(list.size>=1);
            while(list.size>1)
                pool.store( list.popTail() )->free();

            assert(1==list.size);
            list.head->free();
            reading = list.head;
        }

        void Beads:: gc(const uint8_t amount) noexcept
        {
            // pool to sorted list
            Bead::List temp;
            Core::PoolToList::Make(temp,pool);
            temp.sortByIncreasingAddress();

            // garbage to new size
            {
                const size_t newSize = NewSize(amount,temp.size);
                while(temp.size>newSize) delete temp.popTail();
            }

            // restore pool
            Core::ListToPool::Make(pool,temp);
        }

        void Beads:: release() noexcept
        {
            assert(list.size>=1);
            list.sortByIncreasingAddress();
            while(pool.size>0) delete pool.query();
            while(list.size>1) delete list.popTail();
            assert(1==list.size);
            list.head->free();
            reading = list.head;
        }


        void Beads:: append(const void * const entry, const size_t bytes)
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

        bool Beads:: pickup(char &C) noexcept
        {
            assert(reading);
            assert(list.owns(reading));

        TRY_PICKUP:
            if(!reading->pickup(C))
            {
                Bead * const next = reading->next;
                if(!next)
                {
                    return false;
                }
                reading = next;
                goto TRY_PICKUP;
            }

            return true;
        }

        void  Beads:: unread(const char C)
        {
            assert(reading);
            assert(list.owns(reading));
            while( !reading->unread(C) )
            {
                Bead * const prev = reading->prev;
                if(!prev)
                    throw Specific::Exception("Memory::Beads","unable to unread '%s'", ASCII::Printable::Text(C));
                reading = prev;
            }
        }


        size_t Beads:: pickup(void * const entry, const size_t bytes) noexcept
        {
            assert( !(0==entry&&bytes>0) );
            assert(reading);
            assert(list.owns(reading));

            size_t n = bytes; if(n<=0) return 0;
            char * p = static_cast<char *>(entry);
            size_t t = 0;
            
        TRY_PICKUP:
            assert(n>0);
            const size_t r = reading->pickup(p,n);
            if(r<=0)
            {
                Bead * const next = reading->next;
                if(!next)
                {
                    return t;
                }
                reading = next;
                goto TRY_PICKUP;
            }
            assert(r>0);
            n -= r;
            t += r;
            if(n<=0) return t;
            p += r;
            goto TRY_PICKUP;
        }


        size_t Beads:: writable()
        {
            Bead * const bead = tail();
            assert(bead->writable()>0);
            return bead->writable();
        }

        std::ostream & operator<<(std::ostream &os, const Beads &beads)
        {
            for(const Bead *b=beads->head;b;b=b->next)
                os << *b;
            return os;
        }


        void  Beads:: update(Hashing::Function &H)  const noexcept
        {
            for(const Bead *b=list.head;b;b=b->next)
                b->update(H);
        }

        size_t Beads:: written() const noexcept
        {
            size_t t = 0;
            for(const Bead *b=list.head;b;b=b->next)
                t += b->written();
            return t;
        }

        void Beads:: append(const char * const text)
        {
            if(text) append(text,strlen(text));
        }

        void Beads:: append(const ReadOnlyBuffer &buff)
        {
            append( buff.ro(), buff.length() );
        }

        Beads & Beads:: operator<<(const char C)
        {
            append(C);
            return *this;
        }

        Beads & Beads:: operator<<(const char * const text)
        {
            append(text);
            return *this;
        }

        Beads & Beads:: operator<<(const ReadOnlyBuffer &buff)
        {
            append(buff);
            return *this;
        }



    }

}

#include "y/hashing/md.hpp"
#include "y/hashing/function.hpp"

namespace Yttrium
{
    namespace Memory
    {
        Hashing::Digest Beads:: md(Hashing::Function &H) const
        {
            H.set();
            update(H);
            return Hashing::MD::Of(H);
        }

    }

}


#include "y/stream/input.hpp"
namespace Yttrium
{
    namespace Memory
    {

        void Beads:: fillWith(InputStream &fp)
        {
            Bead * bead = tail(); assert(bead->writable()>0);
            while(true)
            {
                const size_t wnum = bead->writable(); assert(wnum>0);
                const size_t rnum = fp.query(bead->wptr,wnum);
                bead->wptr += rnum;
                if(rnum<wnum)
                {
                    assert( bead->isWritable() );
                    return;
                }
                else
                {
                    bead = pushed();
                }
            }
            
        }

    }
}



