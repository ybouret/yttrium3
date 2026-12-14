
#ifndef Y_Counting_Schedule_Included
#define Y_Counting_Schedule_Included 1

#include "y/counting/counting.hpp"
#include "y/container/contiguous/readable.hpp"
#include "y/string/fwd.hpp"

namespace Yttrium
{

    //__________________________________________________________________________
    //
    //
    //
    //! base class for counting as array of indices
    //
    //
    //__________________________________________________________________________
    class Schedule : public Counting, public ContiguousReadable<size_t>
    {
    protected:
        explicit Schedule(const Cardinality) noexcept; //!< setup with cardinality
    public:
        virtual ~Schedule() noexcept;                  //!< cleanup

        Core::String<char> str() const;
    private:
        Y_Disable_Copy_And_Assign(Schedule); //!< discarding
    };

}

#endif // !Y_Counting_Schedule_Included
