//! \file

#ifndef Y_Concurrent_Subdivisions_Included
#define Y_Concurrent_Subdivisions_Included 1

#include "y/concurrent/subdivision.hpp"
#include "y/concurrent/splitting/scheme.hpp"

namespace Yttrium
{
    namespace Concurrent
    {

        //______________________________________________________________________
        //
        //
        //
        //! Subdivision interface
        //
        //
        //______________________________________________________________________
        class Subdivisions : public Splitting::Scheme
        {
        public:
            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________

            //! setup parallelism and new local memory
            explicit Subdivisions(const size_t);

            //! setup by no-throw copy of scheme
            explicit Subdivisions(const Splitting::Scheme &) noexcept;

            //! cleanup
            virtual ~Subdivisions() noexcept; 


            //__________________________________________________________________
            //
            //
            // Interface
            //
            //__________________________________________________________________


            virtual const Subdivision & sub(const size_t) const noexcept = 0; //!< \return subdivision in [1:ncpu]
            Subdivision &               sub(const size_t)       noexcept;     //!< \return subdivision in [1:ncpu]

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________
            void updateLocalCaches() noexcept;          //!< update local caches from shared memory
            void removeLocalCaches() noexcept;          //!< remove all local caches, keep shared memory
            void ensureLocalCaches(const size_t bytes); //!< check memory and update
            


            //! store successive node addresses per subdivision
            template <typename NODE> inline
            void link(NODE * node)
            {
                typedef NODE * NodePtr;
                assert(0!=node);
                ensureLocalCaches(sizeof(NodePtr));
                for(size_t i=1;i<=parallelism;++i,node=node->next)
                {
                    Subdivision &target = sub(i);
                    assert(node);
                    assert(target.entry);
                    assert(target.bytes>=sizeof(NodePtr));
                    *(NodePtr *)target.entry = node;
                }
            }

            //__________________________________________________________________
            //
            //
            // Cameo::Addenda helpers
            //
            //__________________________________________________________________

            //! helper to link a Cameo::Addition<T> per subdivision
            /**
             \param addenda Cameo::Addenta<T>
             */
            template <typename ADDENDA> inline
            void attach(ADDENDA &addenda)
            {
                link( addenda.make(parallelism) );
            }

            //! helper to link a Cameo::Addition<T> per subdivision
            /**
             \param addenda Cameo::Addenta<T>
             \param minCapacity min capacity of new Cameo::Addtion if needed
             */
            template <typename ADDENDA> inline
            void attach(ADDENDA &addenda, const size_t minCapacity)
            {
                link( addenda.make(parallelism,minCapacity) );
            }



        private:
            Y_Disable_Copy_And_Assign(Subdivisions); //!< discarded


        };

    }

}

#endif // !Y_Concurrent_Subdivisions_Included


