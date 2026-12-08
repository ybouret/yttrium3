//! \file

#ifndef Y_Memory_Bead_Included
#define Y_Memory_Bead_Included 1

#include "y/object/light.hpp"
#include "y/core/list/cxx.hpp"
#include "y/core/pool/cxx.hpp"
#include "y/ostream-proto.hpp"

namespace Yttrium
{
    namespace Memory
    {

        //______________________________________________________________________
        //
        //
        //
        //! I/O chunk of memory
        //
        //
        //______________________________________________________________________
        class Bead : public LightObject
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            static const size_t     One = 1;       //!< alias
            static const unsigned   MinBlockShift; //!< alias from Archon
            static const unsigned   MaxBlockShift; //!< alias from Archon
            typedef CxxListOf<Bead> List;          //!< alias
            typedef CxxPoolOf<Bead> Pool;          //!< alias

            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
            explicit Bead(const unsigned blockShift);
            virtual ~Bead() noexcept;
            Y_OSTREAM_PROTO(Bead);

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________
            void     free()         noexcept; //!< free/clear content
            void     restart()      noexcept; //!< restart reading pointer
            bool     sanity() const noexcept; //!< helper to debug

            bool   append(const char C) noexcept;
            size_t append(const void * entry, const size_t bytes) noexcept;

            bool   remove(char &C) noexcept;



            bool   isWritable() const noexcept; //! \return wptr<last
            bool   isReadable() const noexcept; //! \return rptr<wptr>

            //__________________________________________________________________
            //
            //
            // Members
            //
            //__________________________________________________________________
            char * const       base;
            char *             wptr;
            const char *       rptr;
            const char * const last;
            Bead *             next;
            Bead *             prev;
            const unsigned     shft;

        private:
            Y_Disable_Copy_And_Assign(Bead);
        };



    }
}



#endif // !Y_Memory_Bead_Included


