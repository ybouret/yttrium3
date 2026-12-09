
//! \file

#ifndef Y_Memory_Beads_Included
#define Y_Memory_Beads_Included 1

#include "y/memory/bead.hpp"
#include "y/type/proxy.hpp"
#include "y/ability/collectable.hpp"
#include "y/ability/recyclable.hpp"
#include "y/object/counted.hpp"
namespace Yttrium
{
    namespace Hashing { class Digest; }
    class InputStream;

    namespace Memory
    {
        class ReadOnlyBuffer;

        //______________________________________________________________________
        //
        //
        //
        //! Multiple Beads for linear I/O
        //
        //
        //______________________________________________________________________
        class Beads :
        public CountedObject,
        public Proxy<const Bead::List>,
        public Recyclable,
        public Collectable
        {
        public:
            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
            explicit Beads(const unsigned beadBlockShift); //!< setup \param beadBlockShift for all beads
            virtual ~Beads() noexcept;                     //!< cleanup
            Y_OSTREAM_PROTO(Beads);                        //!< display

            //__________________________________________________________________
            //
            //
            // Interface
            //
            //__________________________________________________________________
            virtual void free()            noexcept;
            virtual void gc(const uint8_t) noexcept;
            virtual void release()         noexcept;

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________
            void   restart()      noexcept;                      //!< retstart all beads for reading
            void   append(const char);                           //!< append new char
            void   append(const void * const, const size_t);     //!< append block
            bool   pickup(char &) noexcept;                      //!< \return true iff a char was picked up
            size_t pickup(void * const, const size_t) noexcept;  //!< \return picked up bytes
            void   unread(const char);                           //!< unread char, exception upon failure
            void   update(Hashing::Function &)  const noexcept;  //!< update hashing function
            size_t written()                    const noexcept;  //!< \return total written bytes
            Hashing::Digest md(Hashing::Function &)      const;  //!< \return exact hashing digest

            void    append(const char * const);     //!< append text content
            void    append(const ReadOnlyBuffer &); //!< append buffer content
            size_t  writable();                     //!< \return always positive writable tail

            Beads & operator<<(const char);             //!< \return *this with added char
            Beads & operator<<(const char * const);     //!< \return *this with added text
            Beads & operator<<(const ReadOnlyBuffer &); //!< \return *this with added buffer

            void fillWith(InputStream&); //!< append content bead-wise


            //__________________________________________________________________
            //
            //
            // Members
            //
            //__________________________________________________________________
            const unsigned blockShift; //!< for each (new) bead

        private:
            Bead::List     list;       //!< current   list
            Bead *         reading;    //!< current   reading
            Bead::Pool     pool;       //!< available pool

            Y_Disable_Copy_And_Assign(Beads); //!< discarded
            Y_Proxy_Decl();                   //!< helper
            Bead *  pushed();                 //!< newly pushed, from pool or new
            Bead *  tail();                   //!< check writable tail
        };

    }

}
#endif // !Y_Memory_Beads_Included
