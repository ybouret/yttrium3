
//! \file

#ifndef Y_Ink_Filter_Included
#define Y_Ink_Filter_Included 1

#include "y/field/2d.hpp"
#include "y/check/static.hpp"
#include "y/mkl/transpose-of.hpp"
#include "y/pointer/keyed.hpp"

namespace Yttrium
{
    namespace Ink
    {

        typedef Field::Layout2D FilterLayout;

        class FilterCore
        {
        public:
            static const char * const CallSign;

            explicit FilterCore() noexcept;
            virtual ~FilterCore() noexcept;

            static FilterLayout GetLayout(const size_t numItems);


        private:
            Y_Disable_Copy_And_Assign(FilterCore);
        };

        template <typename T>
        class Filter : public Field::In2D<T>,  public FilterCore
        {
        public:
            typedef Field::In2D<T>                      FieldType;
            typedef Keyed<const String, ArcPtr<Filter>> Handle;
            using FieldType::lower;
            using FieldType::upper;


            template <typename UID, typename U>
            inline explicit Filter(const UID &  fname,
                                   const U *    coeff,
                                   const size_t count) :
            FieldType(fname,GetLayout(count) ),
            FilterCore(),
            positiveDelta( upper().x ),
            negativeDelta( lower().x )
            {
                assert(coeff);
                for(unit_t dy=negativeDelta;dy<=positiveDelta;++dy)
                {
                    for(unit_t dx=negativeDelta;dx<=positiveDelta;++dx)
                    {
                        (*this)[dy][dx] = *(coeff++);
                    }
                }

            }

            template <typename UID, typename U>
            inline explicit Filter(const UID &  fname,
                                   const TransposeOf_ &,
                                   const U *    coeff,
                                   const size_t count) :

            FieldType( fname, GetLayout(count) ),
            FilterCore(),
            positiveDelta( upper().x ),
            negativeDelta( lower().x )
            {
                assert(coeff);
                for(unit_t dx=negativeDelta;dx<=positiveDelta;++dx)
                {
                    for(unit_t dy=negativeDelta;dy<=positiveDelta;++dy)
                    {
                        (*this)[dy][dx] = *(coeff++);
                    }
                }
            }

            inline virtual ~Filter() noexcept {}


            inline std::ostream & display(std::ostream &os) const
            {
                os << this->name << ':' << std::endl;
                for(unit_t dy=positiveDelta;dy>=negativeDelta;--dy)
                {
                    for(unit_t dx=negativeDelta;dx<=positiveDelta;++dx)
                    {
                        os << ' ' << (*this)[dy][dx];
                    }
                    os << std::endl;
                }
                return os;
            }


            const unit_t positiveDelta;
            const unit_t negativeDelta;

        private:
            Y_Disable_Assign(Filter);
        };


    }

}

#define Y_Ink_Filter(NAME,CLASS)           NAME, CLASS::Coeff, CLASS::Count
#define Y_Ink_Filter_Transpose(NAME,CLASS) NAME, TransposeOf, CLASS::Coeff, CLASS::Count

#endif // !Y_Ink_Filter_Included

