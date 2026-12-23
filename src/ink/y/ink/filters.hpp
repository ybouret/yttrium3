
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

        template <typename T>
        class Filters : public CountedObject
        {
        public:
            typedef typename Filter<T>::Handle      FilterHandle;
            typedef Keyed<String, ArcPtr<Filters> > Handle;

            inline explicit Filters(const Identifier   &hi,
                                    const FilterHandle &hx,
                                    const FilterHandle &hy) noexcept :
            CountedObject(),
            id(hi),
            Fx(hx),
            Fy(hy)
            {

            }

            inline Filters(const Filters &other) noexcept :
            CountedObject(),
            id(other.id),
            Fx(other.Fx),
            Fy(other.Fy)
            {
            }

            inline virtual ~Filters() noexcept
            {

            }

            inline const String & key() const noexcept { return *id; }

            template <typename U> inline
            V2D<T> apply(const Pixmap<U> &source, const unit_t x, const unit_t y)
            {
                return V2D<T>(Fx.apply(source,x,y),Fy.apply(source,x,y));
            }

            template <typename CLASS>
            static inline Filters * Create(const String &name)
            {
                const Identifier   myId = name;
                const FilterHandle myFx = new Filter<T>( CLASS::Coeff, CLASS::Count, FilterTranspose );
                const FilterHandle myFy = new Filter<T>( CLASS::Coeff, CLASS::Count, FilterStraight  );
                return new Filters(myId,myFx,myFy);
            }

            template <typename CLASS>
            static inline Filters * Create(const char * const name)
            {
                const String _(name);
                return Create<CLASS>(_);
            }


            const Identifier   id;
            const FilterHandle Fx;
            const FilterHandle Fy;

        private:
            Y_Disable_Assign(Filters);
        };

    }
}



#endif // !Y_Ink_Filters_Included
