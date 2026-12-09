//! \file

#ifndef Y_Memory_Bead_Included
#define Y_Memory_Bead_Included 1

#include "y/object/light.hpp"
#include "y/core/list/cxx.hpp"
#include "y/core/pool/cxx.hpp"
#include "y/ostream-proto.hpp"

namespace Yttrium
{

    namespace Hashing { class Function; }

    namespace Memory
    {

        //______________________________________________________________________
        //
        //
        //
        //! I/O on a chunk of memory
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
            explicit Bead(const unsigned blockShift); //!< setup \param blockShift chunk has 2^blockShift bytes
            virtual ~Bead() noexcept;                 //!< cleanup
            Y_OSTREAM_PROTO(Bead);                    //!< display

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________
            void     free()             noexcept; //!< free/clear content
            void     restart()          noexcept; //!< restart reading pointer
            bool     sanity()     const noexcept; //!< helper to debug
            bool     isWritable() const noexcept; //!< \return wptr<last
            bool     isReadable() const noexcept; //!< \return rptr<wptr

            size_t   written()  const noexcept; //!< \return written  bytes
            size_t   readable() const noexcept; //!< \return readable bytes
            size_t   writable() const noexcept; //!< \return writable bytes

            bool   append(const char)                       noexcept; //!< \return true iff char was appended
            size_t append(const void * const, const size_t) noexcept; //!< \return number of appended bytes
            bool   pickup(char &)                           noexcept; //!< \return true iff a char was picked up
            size_t pickup(void * const, const size_t)       noexcept; //!< \return picked up bytes
            bool   unread(const char)                       noexcept; //!< \return true iff character was stored at rptr
            void   update(Hashing::Function &)        const noexcept; //!< run on written data

            //__________________________________________________________________
            //
            //
            // Members
            //
            //__________________________________________________________________
        private:
            friend class Beads;
            char * const       base; //!< base address
            char *             wptr; //!< write pointer
            const char *       rptr; //!< read pointer
            const char * const last; //!< first invalid address

        public:
            Bead *             next; //!< for list/pool
            Bead *             prev; //!< for list/pool
            const unsigned     shft; //!< blockShift for allocator

        private:
            Y_Disable_Copy_And_Assign(Bead); //!< discarded
        };



    }
}



#endif // !Y_Memory_Bead_Included


