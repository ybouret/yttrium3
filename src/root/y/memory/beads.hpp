
//! \file

#ifndef Y_Memory_Beads_Included
#define Y_Memory_Beads_Included 1

#include "y/memory/bead.hpp"
#include "y/type/proxy.hpp"
#include "y/ability/collectable.hpp"
#include "y/ability/recyclable.hpp"

namespace Yttrium
{
    namespace Memory
    {

        //______________________________________________________________________
        //
        //
        //
        //! Multiple Beads for linear I/O
        //
        //
        //______________________________________________________________________
        class Beads :
        public Proxy<const Bead::List>,
        public Recyclable
        {
        public:
            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
            explicit Beads(const unsigned beadBlockShift);
            virtual ~Beads() noexcept;
            Y_OSTREAM_PROTO(Beads);

            //__________________________________________________________________
            //
            //
            // Interface
            //
            //__________________________________________________________________

            virtual void free() noexcept;

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________
            void restart()       noexcept; //!< retstart all beads for reading
            bool pickup(char &C) noexcept;
            void append(const char);
            void append(void * const, const size_t);

            const unsigned blockShift;

        private:
            Bead::List     list;     //!< current   list
            Bead *         reading;  //!< current reading
            Bead::Pool     pool;     //!< available pool

            Bead *  pushed(); //!< newly pushed, from pool or new
            Bead *  tail();   //!< check writable tail

        private:
            Y_Disable_Copy_And_Assign(Beads);
            Y_Proxy_Decl();
        };

    }

}
#endif // !Y_Memory_Beads_Included
