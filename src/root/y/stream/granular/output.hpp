
//! \file

#ifndef Y_Granular_Output_Included
#define Y_Granular_Output_Included 1

#include "y/stream/granular/stream.hpp"
#include "y/stream/output.hpp"

namespace Yttrium
{
    //__________________________________________________________________________
    //
    //
    //
    //! Output Granular Stream
    //
    //
    //__________________________________________________________________________
    class GranularOutput : public OutputStream, public GranularStream
    {
    public:
        //______________________________________________________________________
        //
        //
        // C++
        //
        //______________________________________________________________________

        //! setup
        /**
         \param name compatible name
         \param data compatible data
         */
        template <typename NAME, typename DATA> inline
        explicit GranularOutput(const NAME &name,
                                const DATA &data) :
        OutputStream(name),
        GranularStream(data)
        {
        }

        //! cleanup
        virtual ~GranularOutput() noexcept;

        //______________________________________________________________________
        //
        //
        // Interface
        //
        //______________________________________________________________________

        virtual void write(const char);
        virtual void write(const void * const, const size_t);
        virtual void flush();

        

    private:
        Y_Disable_Copy_And_Assign(GranularOutput); //!< discarded
    };

}


#endif // !Y_Granular_Output_Included

