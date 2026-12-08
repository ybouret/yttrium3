#include "y/memory/bead.hpp"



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
            explicit Beads(const unsigned beadBlockShift);
            virtual ~Beads() noexcept;
            Y_OSTREAM_PROTO(Beads);


            virtual void free() noexcept;

            void restart()       noexcept;
            bool remove(char &C) noexcept;
            void append(const char);
            void append(void * const, const size_t);

            const unsigned blockShift;

        private:
            Bead::List     list;     //!< current   list
            Bead *         reading;  //!< current reading
            Bead::Pool     pool;     //!< available pool

            Bead *  pushed(); //!< newly pushed, from pool or new
            Bead *  tail();   //!< check writable tail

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

        Beads:: Beads(const unsigned beadBlockShift)  :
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

        bool Beads:: remove(char &C) noexcept
        {
            assert(reading);
            assert(list.owns(reading));

        TRY_REMOVE:
            if(!reading->remove(C))
            {
                Bead * const next = reading->next;
                if(!next)
                {
                    //std::cerr << "EOF" << std::endl;
                    return false;
                }
                reading = next;
                goto TRY_REMOVE;
            }

            return true;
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
#include "y/format/hexadecimal.hpp"

using namespace Yttrium;

Y_UTEST(memory_beads)
{
    Core::Rand ran;
    Y_SIZEOF(Memory::Bead);
    Y_SIZEOF(Memory::Beads);
    std::cerr << std::endl;

    Y_PRINTV(Memory::Bead::MinBlockShift);
    Y_PRINTV(Memory::Bead::MaxBlockShift);
    std::cerr << std::endl;

    Memory::Beads beads(4);
    uint8_t       chunk[50];
    Random::Fill(ran,chunk,sizeof(chunk));

    Hexadecimal::Display(std::cerr,chunk,sizeof(chunk)) << std::endl;

    beads.append('y');
    std::cerr << beads << std::endl;

    {
        char C = 0;
        Y_CHECK(beads.remove(C));
        Y_CHECK( 'y' == C );
    }

    beads.free();

    beads.append(chunk,sizeof(chunk));
    std::cerr << beads << std::endl;

    for(size_t cycle=1;cycle<=3;++cycle)
    {
        std::cerr << "#cycle = " << cycle << std::endl;
        for(size_t i=0;i<sizeof(chunk);++i)
        {
            char C = 0;
            Y_ASSERT(beads.remove(C));
            const uint8_t source = C;
            const uint8_t target = chunk[i];
            Y_ASSERT(source==target);
        }

        beads.restart();
    }





}
Y_UDONE()

