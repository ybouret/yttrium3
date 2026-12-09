
#include "y/stream/granular/input.hpp"

namespace Yttrium
{

    GranularInput:: ~GranularInput() noexcept
    {
    }


    bool GranularInput:: query(char &C)
    {
        return (*this)->pickup(C);
    }

    size_t GranularInput:: query(void * const blockAddr, const size_t blockSize)
    {
        return (*this)->pickup(blockAddr,blockSize);
    }

    void GranularInput:: store(const char C)
    {
        (*this)->unread(C);
    }

    

}
