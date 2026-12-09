#include "y/utest/run.hpp"
#include "y/stream/granular/output.hpp"
#include "y/stream/granular/input.hpp"



#include "y/stream/libc/input.hpp"




using namespace Yttrium;

Y_UTEST(stream_granular)
{

    GranularStream gdata(8);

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


    //GranularOutput out("out",gdata);
    //



}
Y_UDONE()

