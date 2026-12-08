#include "y/memory/beads.hpp"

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
        Y_CHECK(beads.pickup(C));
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
            Y_ASSERT(beads.pickup(C));
            const uint8_t source = C;
            const uint8_t target = chunk[i];
            Y_ASSERT(source==target);
        }

        beads.restart();
    }





}
Y_UDONE()

