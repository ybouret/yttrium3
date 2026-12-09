#include "y/stream/granular/output.hpp"

namespace Yttrium
{

    void GranularOutput:: flush()
    {
    }

    void GranularOutput:: write(const char C)
    {
        (*this)->append(C);
    }

    void GranularOutput:: write(const void * const blockAddr, const size_t blockSize)
    {
        assert( !(0==blockAddr&&blockSize>0) );
        (*this)->append(blockAddr,blockSize);
    }

    GranularOutput:: ~GranularOutput() noexcept {}
}
