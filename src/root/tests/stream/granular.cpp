#include "y/utest/run.hpp"
#include "y/stream/output.hpp"
#include "y/memory/beads.hpp"

namespace Yttrium
{
    class GranularStream : public ArcPtr<Memory::Beads>
    {
    public:
        GranularStream(const unsigned &blockShift);
        GranularStream(const ArcPtr<Memory::Beads> &) noexcept;
        GranularStream(const GranularStream &) noexcept;
        virtual ~GranularStream() noexcept;

    private:
        Y_Disable_Assign(GranularStream);
    };

}

namespace Yttrium
{

    GranularStream:: GranularStream(const unsigned &blockShift) :
    ArcPtr<Memory::Beads>( new Memory::Beads(blockShift) )
    {

    }

    GranularStream:: GranularStream(const ArcPtr<Memory::Beads> &shared) noexcept :
    ArcPtr<Memory::Beads>(shared)
    {
    }


    GranularStream:: ~GranularStream() noexcept
    {

    }
}

namespace Yttrium
{
    class GranularOutput : public OutputStream, public GranularStream
    {
    public:
        template <typename NAME, typename DATA> inline
        explicit GranularOutput(const NAME &name,
                                const DATA &data) :
        OutputStream(name),
        GranularStream(data)
        {
        }

        virtual void write(const char);
        virtual void write(const void * const, const size_t);
        virtual void flush();

        virtual ~GranularOutput() noexcept;


    private:
        Y_Disable_Copy_And_Assign(GranularOutput);
    };

}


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

using namespace Yttrium;

Y_UTEST(stream_granular)
{

    GranularOutput output("hello",8);

}
Y_UDONE()

