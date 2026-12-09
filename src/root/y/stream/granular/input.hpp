

//! \file

#ifndef Y_Granular_Input_Included
#define Y_Granular_Input_Included 1

#include "y/stream/granular/stream.hpp"
#include "y/stream/input.hpp"

namespace Yttrium
{

    //__________________________________________________________________________
    //
    //
    //
    //! Input Granular Stream
    //
    //
    //__________________________________________________________________________
    class GranularInput : public InputStream, public GranularStream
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
        explicit GranularInput(const NAME &name,
                               const DATA &data) :
        InputStream(name),
        GranularStream(data)
        {
        }

        //! cleanup
        virtual ~GranularInput() noexcept;

        //______________________________________________________________________
        //
        //
        // Interface
        //
        //______________________________________________________________________
        virtual bool   query(char &);
        virtual size_t query(void * const, const size_t);
        virtual void   store(const char);


    private:
        Y_Disable_Copy_And_Assign(GranularInput); //!< discarded
    };

}


#endif // !Y_Granular_Input_Included

