#include "y/memory/beads.hpp"

#include "y/utest/run.hpp"
#include "y/core/rand.hpp"
#include "y/random/fill.hpp"
#include "y/format/hexadecimal.hpp"
#include "y/hashing/sha1.hpp"
#include "y/hashing/md.hpp"
#include "y/container/cxx/array.hpp"

using namespace Yttrium;


namespace
{

    static inline
    void testBasic(Core::Rand &ran)
    {


        {
            Memory::Bead bead(4);
            Y_CHECK(bead.append('y'));
            char C = 0;
            Y_CHECK(bead.pickup(C));
            Y_CHECK(bead.unread('b'));
            Y_CHECK(bead.pickup(C));
            Y_CHECK('b' == C);
        }


        Hashing::SHA1         H;
        Memory::Beads         beads(4);
        uint8_t               chunk[50]; Random::Fill(ran,chunk,sizeof(chunk));
        const Hashing::Digest hash_org = Hashing::MD::Of(H,chunk,sizeof(chunk));
        Hexadecimal::Display(std::cerr,chunk,sizeof(chunk)) << std::endl;



        {
            beads.append('y');
            std::cerr << beads << std::endl;
            char C = 0;
            Y_CHECK(beads.pickup(C));
            Y_CHECK( 'y' == C );
            beads.free();
        }

        {
            beads << "Hello, World!" << " Lorem Ipsum";
            Y_PRINTV(beads->size);
            Y_PRINTV(beads.written());

            const size_t count = beads.written();
            for(size_t i=0;i<count;++i)
            {
                char C = 0;
                Y_ASSERT( beads.pickup(C) );
            }

            for(size_t i=0;i<count;++i)
            {
                char C = 0;
                Random::Fill(ran,&C,1,'A','Z');
                beads.unread(C);
            }

            beads.free();
        }


        beads.append(chunk,sizeof(chunk));
        std::cerr << beads << std::endl;

        const Hashing::Digest hash_end = beads.md(H);
        std::cerr << "hash_org=" << hash_org << std::endl;
        std::cerr << "hash_end=" << hash_end << std::endl;
        Y_CHECK(hash_org==hash_end);

        for(size_t cycle=1;cycle<=3;++cycle)
        {
            std::cerr << "#cycle = " << cycle << std::endl;
            for(size_t i=0;i<sizeof(chunk);++i)
            {
                char C = 0;
                Y_ASSERT(beads.pickup(C));
                const uint8_t source = (uint8_t)C;
                const uint8_t target = chunk[i];
                Y_ASSERT(source==target);
            }

            beads.restart();
        }
    }

    static inline size_t Delta(Core::Rand &ran)
    {
        return 20 + ran.leq<size_t>(20);
    }

    static inline void testAdvanced(Core::Rand &ran)
    {

        Hashing::SHA1 H;
        for(unsigned bs=Memory::Bead::MinBlockShift;bs<=10;++bs)
        {
            std::cerr << "blockShift = " << std::setw(3) << bs << " : ";
            Memory::Beads beads(bs);
            size_t        count = 0;
            for(size_t blen = Delta(ran); blen <= 10000; blen += Delta(ran) )
            {
                if(0 == (count++%10)) (std::cerr << '.').flush();

                // create data
                CxxArray<uint8_t> source(blen); Y_ASSERT(source.size()==blen);
                Random::Fill(ran,source.begin(),blen);
                const Hashing::Digest hash_org = Hashing::MD::Of(H,source(), source.size());

                // append data into beads
                {
                    size_t          toAppend = blen;
                    const uint8_t * location = source();
                    while(toAppend)
                    {
                        const size_t todo = ran.leq(toAppend);
                        beads.append(location,todo);
                        location += todo;
                        toAppend -= todo;
                    }
                    const Hashing::Digest hash_end = beads.md(H);
                    Y_ASSERT(hash_org==hash_end);
                }

                CxxArray<uint8_t> target(blen);

                for(size_t cycle=1;cycle<=8;++cycle)
                {
                    size_t    toRead = blen;
                    uint8_t * output = target();

                    while(toRead)
                    {
                        const size_t todo = ran.leq(toRead);
                        const size_t done = beads.pickup(output,todo);
                        Y_ASSERT(done==todo);
                        output += done;
                        toRead -= done;
                    }

                    const Hashing::Digest hash_new = Hashing::MD::Of(H,target(), target.size());
                    Y_ASSERT(hash_new == hash_org);

                    target.ld(0);
                    beads.restart();
                }



                // clear
                beads.free();
            }

            std::cerr << std::endl;

        }



    }


}

Y_UTEST(memory_beads)
{
    Core::Rand ran;
    Y_SIZEOF(Memory::Bead);
    Y_SIZEOF(Memory::Beads);
    std::cerr << std::endl;

    Y_PRINTV(Memory::Bead::MinBlockShift);
    Y_PRINTV(Memory::Bead::MaxBlockShift);
    std::cerr << std::endl;

    testBasic(ran);

    testAdvanced(ran);



}
Y_UDONE()

