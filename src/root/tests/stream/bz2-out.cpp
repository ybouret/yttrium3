#include "y/stream/bz2/output.hpp"
#include "y/utest/run.hpp"

#include "y/stream/libc/input.hpp"
#include "y/core/rand.hpp"

using namespace Yttrium;

Y_UTEST(stream_bz2_out)
{
    Core::Rand ran;

    if(argc>1)
    {
        const String inpName = argv[1];
        String       outName = Y_STDOUT;
        if(argc>2)   outName = argv[2];

        InputFile    inpFile(inpName);
        BZ2::Output  outFile(outName,9,0);

        char buffer[8];

        while(true)
        {
            const size_t nb = ran.in<size_t>(1,sizeof(buffer)); Y_ASSERT(nb>0);
            const size_t nr = inpFile.query(buffer,nb);
            if(nr)
            {
                outFile.write(buffer,nr);
            }

            if(nr<nb) break;
            

        }


    }
}
Y_UDONE()
