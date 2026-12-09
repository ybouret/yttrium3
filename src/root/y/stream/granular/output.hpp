
//! \file

#ifndef Y_Granular_Output_Included
#define Y_Granular_Output_Included 1

#include "y/stream/granular/stream.hpp"
#include "y/stream/output.hpp"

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
        virtual ~GranularOutput() noexcept;

        virtual void write(const char);
        virtual void write(const void * const, const size_t);
        virtual void flush();

        

    private:
        Y_Disable_Copy_And_Assign(GranularOutput);
    };

}


#endif // !Y_Granular_Output_Included

