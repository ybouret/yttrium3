

//! \file

#ifndef Y_Handy_JointHeavyList_Included
#define Y_Handy_JointHeavyList_Included 1

#include "y/handy/list-proto.hpp"
#include "y/handy/node/heavy.hpp"
#include "y/handy/cache/shared.hpp"
#include "y/threading/single-threaded-class.hpp"


namespace Yttrium
{
    namespace Handy
    {


        //______________________________________________________________________
        //
        //
        //
        //! Basic List of light nodes
        //
        //
        //______________________________________________________________________
        template <typename T, typename THREADING_POLICY = SingleThreadedClass>
        class JointHeavyList : public ListProto< HeavyNode<T>, SharedCache, THREADING_POLICY>
        {
        public:
            Y_Args_Expose(T,Type);
            typedef SharedCache<HeavyNode<T>,THREADING_POLICY> CacheType; //!< alias

            //! setup \param sc shared cache
            inline explicit JointHeavyList( const CacheType &sc ) :
            ListProto< HeavyNode<T>, SharedCache, THREADING_POLICY>(sc)
            {}

            inline virtual ~JointHeavyList() noexcept {} //!< cleanup

            //! duplicate \param L another list
            inline JointHeavyList(const JointHeavyList &L) :
            ListProto< HeavyNode<T>, SharedCache, THREADING_POLICY>(L)
            {
            }

            //! \return cut head COPY
            inline Type pullHead()
            {
                assert(this->list.head);
                ConstType saved = **this->list.head;
                this->popHead();
                return saved;
            }

            //! \return cut tail COPY
            inline Type pullTail()
            {
                assert(this->list.tail);
                ConstType saved = **this->list.tail;
                this->popTail();
                return saved;
            }


        private:
            Y_Disable_Assign(JointHeavyList); //!< discarded
        };

    }
}

#endif // !Y_Handy_JointHeavyList_Included

