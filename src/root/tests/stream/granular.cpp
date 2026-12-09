#include "y/utest/run.hpp"
#include "y/stream/granular/output.hpp"
#include "y/stream/granular/input.hpp"



#include "y/stream/libc/input.hpp"




using namespace Yttrium;

Y_UTEST(stream_granular)
{

    GranularStream gdata(4);

    {
        GranularInput  inp("inp",gdata);
        if(argc>1)
        {
            const String fileName = argv[1];
            InputFile    fp(fileName);
            inp->fillWith(fp);
        }

        std::cerr << "-- pass 1" << std::endl;
        {
            char C = 0;
            while(inp.query(C)) std::cerr << C;
        }
        std::cerr << std::endl << std::endl;

        std::cerr << "-- pass 2" << std::endl;
        {
            inp->restart();
            String line;
            while(inp.gets(line)) std::cerr << line << std::endl;
        }
        std::cerr << std::endl;
    }

    {
        GranularOutput out("out",gdata);
        out->free();
        out << "Hello, World! " << " Lorem Ipsum" << " and the Story About a Fox...";
        Y_PRINTV(out->written());

        for(size_t iter=0;iter<2;++iter)
        {
            GranularInput inp("inp",gdata);
            inp->restart();
            char C = 0;
            while( inp.query(C) ) std::cerr << C;
            std::cerr << std::endl;
        }
    }



}
Y_UDONE()

