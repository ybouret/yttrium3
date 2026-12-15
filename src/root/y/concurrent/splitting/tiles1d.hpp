
//! \file

#ifndef Y_Concurrent_Splitting_Tiles1D_Included
#define Y_Concurrent_Splitting_Tiles1D_Included 1

#include "y/concurrent/subdivisions.hpp"
#include "y/concurrent/splitting/tile1d.hpp"
#include "y/container/contiguous/writable.hpp"
#include "y/memory/troop.hpp"
#include "y/type/destroy.hpp"
#include "y/object.hpp"
#include "y/core/indent.hpp"

namespace Yttrium
{
    namespace Concurrent
    {

        namespace Splitting
        {
            //__________________________________________________________________
            //
            //
            //
            //! 1D Leap
            //
            //
            //__________________________________________________________________
            template <typename T>
            class Leap1D
            {
            public:
                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________

                //! setup
                /**
                 \param dataOffset data offset
                 \param dataLength data length
                 */
                inline   Leap1D(const T dataOffset,
                                const T dataLength) noexcept :
                offset(dataOffset),
                length(dataLength) {
                }

                //! setup empty

                inline Leap1D() noexcept :
                offset(0),
                length(0) {
                }



                //! duplicate \param other another leap
                inline Leap1D(const Leap1D &other) noexcept :
                offset(other.offset),
                length(other.length) {
                }

                //! cleanup
                inline virtual ~Leap1D()  noexcept {
                    Coerce(offset) = 0;
                    Coerce(length) = 0;
                }

                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
                inline friend bool operator==(const Leap1D &lhs, const Leap1D &rhs) noexcept
                {
                    return lhs.offset == rhs.offset && lhs.length == rhs.length;
                }

                inline friend bool operator!=(const Leap1D &lhs, const Leap1D &rhs) noexcept
                {
                    return lhs.offset != rhs.offset || lhs.length!= rhs.length;
                }
#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)

                //______________________________________________________________
                //
                //
                // Members
                //
                //______________________________________________________________
                const T offset; //!< current offset
                const T length; //!< current length

            private:
                Y_Disable_Assign(Leap1D); //!< discarded

            };

            //__________________________________________________________________
            //
            //
            //
            //! 1D (reusable) Tiles
            //
            //
            //__________________________________________________________________
            template <typename T>
            class Tiles1D :
            public Leap1D<T>,
            public Subdivisions,
            public ContiguousWritable< Tile1D<T> >
            {
            public:
                //______________________________________________________________
                //
                //
                // Definitions
                //
                //______________________________________________________________
                typedef Leap1D<T>                  Leap; //!< alias
                typedef Tile1D<T>                  Tile; //!< alias
                typedef Memory::Troop<Tile,Object> Code; //!< alias
                using Leap::offset;
                using Leap::length;

                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________

                //! setup
                /**
                 \param init       threads of scheme
                 \param sync       PERSITENT lock
                 \param dataOffset data offset
                 \param dataLength data length
                 */
                template <typename INITIALIZER>
                inline explicit Tiles1D(const INITIALIZER &init,
                                        Lockable    &      sync,
                                        const T            dataOffset,
                                        const T            dataLength) :
                Leap(dataOffset,dataLength),
                Subdivisions(init),
                code( new Code(parallelism) )
                {
                    setup(sync);
                }

                //! setup empty (would remap)
                /**
                 \param init threads of scheme
                 \param sync PERSITENT lock
                 */
                template <typename INITIALIZER>
                inline explicit Tiles1D(const INITIALIZER &init,
                                        Lockable          &sync) :
                Leap(),
                Subdivisions(init),
                code( new Code(parallelism) )
                {
                    assert(code);
                    setup(sync);
                }



                //! cleanup
                inline virtual ~Tiles1D() noexcept { assert(code); Destroy(code); }

                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________

                //! remap a new region, keeping same level of parallelism
                /**
                 \param dataOffset data offset
                 \param dataLength data length
                 \param sync PERSISTENT lock
                 */
                inline void remap(const T dataOffset, const T dataLength, Lockable &sync)
                {
                    {
                        Leap &     oldLeap = *this;
                        const Leap newLeap(dataOffset,dataLength);
                        if(oldLeap == newLeap) return; // unchanged
                        Coerce(oldLeap.offset) = newLeap.offset;
                        Coerce(oldLeap.length) = newLeap.length;
                    }
                    setup(sync); // metrics has changed
                }

                //! display cache content \param os output stream \param indent optional indentation
                inline void displayContent(std::ostream &os, const size_t indent=0) const
                {
                    for(size_t i=1;i<=parallelism;++i) {
                        const Tile &t = ask(i);
                        t.displayContent( Core::Indent(os,indent) << t << ": ") << std::endl;
                    }
                }

                //______________________________________________________________
                //
                //
                // Interface
                //
                //______________________________________________________________
                inline virtual size_t              size()                 const noexcept { return parallelism; }
                inline virtual size_t              capacity()             const noexcept { return parallelism; }
                inline virtual const Subdivision & sub(const size_t indx) const noexcept
                {
                    return ask(indx);
                }

            private:
                Y_Disable_Copy_And_Assign(Tiles1D); //!< discarded
                Code * const code;                  //!< inner code
                
                inline virtual const Tile & ask(const size_t indx) const noexcept
                {
                    assert(code);
                    assert(parallelism==code->size);
                    assert(indx>=1);
                    assert(indx<=parallelism);
                    return code->cxx[indx];
                }

                //! (re)create all tiles \param sync sync object
                inline void setup(Lockable &sync) noexcept
                {
                    assert(code);
                    code->free();
                    Tile * tile = code->addr;
                    while(code->size<parallelism)
                    {
                        new (tile++) Tile(parallelism,Coerce(code->size)++,sync,offset,length);
                    }
                    assert(parallelism==code->size);
                    updateLocalCaches();
                }
            };

        }

    }

}

#endif // !Y_Concurrent_Splitting_Tiles1D_Included

