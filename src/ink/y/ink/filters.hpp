
//! \file

#ifndef Y_Ink_Filters_Included
#define Y_Ink_Filters_Included 1

#include "y/ink/filter.hpp"
#include "y/stream/identifier.hpp"
#include "y/pointer/keyed.hpp"

namespace Yttrium
{
    namespace Ink
    {

        //______________________________________________________________________
        //
        //
        //
        //! Named Pair of Filters
        //
        //
        //______________________________________________________________________
        template <typename T>
        class Filters : public CountedObject
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            typedef typename Filter<T>::Handle      FilterHandle; //!< alias
            typedef Keyed<String, ArcPtr<Filters> > Handle;       //!< alias

            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________

            //! setup
            /**
             \param hi identifier
             \param hx filter for x-direction
             \param hy filter for y-direction
             */
            inline explicit Filters(const Identifier   &hi,
                                    const FilterHandle &hx,
                                    const FilterHandle &hy) noexcept :
            CountedObject(),
            id(hi),
            Fx(hx),
            Fy(hy)
            {

            }

            //! duplicate \param other other filters
            inline Filters(const Filters &other) noexcept :
            CountedObject(),
            id(other.id),
            Fx(other.Fx),
            Fy(other.Fy)
            {
            }

            //! cleanup
            inline virtual ~Filters() noexcept
            {
            }

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________

            //! \return name
            inline const String & key() const noexcept { return *id; }
            
            //! create new filters with CLASS::Coeff and CLASS::Count
            /**
             \param name identifier
             \return newly created filters
             */
            template <typename CLASS>
            static inline Filters * Create(const String &name)
            {
                const Identifier   myId = name;
                const FilterHandle myFx = new Filter<T>( CLASS::Coeff, CLASS::Count, FilterTranspose );
                const FilterHandle myFy = new Filter<T>( CLASS::Coeff, CLASS::Count, FilterStraight  );
                return new Filters(myId,myFx,myFy);
            }

            //! alias \param name identfier
            template <typename CLASS>
            static inline Filters * Create(const char * const name)
            {
                const String _(name);
                return Create<CLASS>(_);
            }

            //__________________________________________________________________
            //
            //
            // Members
            //
            //__________________________________________________________________
            const Identifier   id; //!< identifier
            const FilterHandle Fx; //!< x-direction filter
            const FilterHandle Fy; //!< y-direction filter

        private:
            Y_Disable_Assign(Filters); //!< discarded
        };

    }
}



#endif // !Y_Ink_Filters_Included
