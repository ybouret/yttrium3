#include "y/utest/run.hpp"
#include "y/stream/output.hpp"
#include "y/memory/beads.hpp"
#include "y/calculus/meta2.hpp"

namespace Yttrium
{

    class GranularStream
    {
    public:
        static const size_t DefaultBlockBytes = BUFSIZ;

        explicit GranularStream()
        {
        }

        virtual ~GranularStream() noexcept
        {
        }

    private:
        Y_Disable_Copy_And_Assign(GranularStream);
    };

}

using namespace Yttrium;

Y_UTEST(stream_granular)
{

}
Y_UDONE()

