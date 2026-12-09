#include "y/utest/run.hpp"
#include "y/stream/granular/output.hpp"
#include "y/stream/granular/input.hpp"








using namespace Yttrium;

Y_UTEST(stream_granular)
{

    GranularStream gdata(8);
    GranularOutput out("out",gdata);
    GranularInput  inp("inp",gdata);

}
Y_UDONE()

