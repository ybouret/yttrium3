
//! \file

#ifndef Y_Ink_Filter_Included
#define Y_Ink_Filter_Included 1

#include "y/field/2d.hpp"
#include "y/check/static.hpp"
#include "y/mkl/transpose-of.hpp"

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
        class Filter : public FilterCore, public Field::In2D<T>
        {
        public:
            typedef Field::In2D<T> FieldType;
            using FieldType::lower;
            using FieldType::upper;


            template <typename UID, typename U>
            inline explicit Filter(const UID &  fname,
                                   const U *    coeff,
                                   const size_t count) :
            FilterCore(),
            FieldType(fname,GetLayout(count) ),
            delta( upper().x )
            {
                assert(coeff);
                for(unit_t dy=-delta;dy<=delta;++dy)
                {
                    for(unit_t dx=-delta;dx<=delta;++dx)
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
            FilterCore(),
            FieldType( fname, GetLayout(count) ),
            delta( upper().x )
            {
                assert(coeff);
                for(unit_t dx=-delta;dx<=delta;++dx)
                {
                    for(unit_t dy=-delta;dy<=delta;++dy)
                    {
                        (*this)[dy][dx] = *(coeff++);
                    }
                }
            }

            inline std::ostream & display(std::ostream &os) const
            {
                os << this->name << std::endl;
                for(unit_t dy=delta;dy>=-delta;--dy)
                {
                    for(unit_t dx=-delta;dx<=delta;++dx)
                    {
                        os << ' ' << (*this)[dy][dx];
                    }
                    os << std::endl;
                }
                return os;
            }



            inline virtual ~Filter() noexcept {}

            const unit_t delta;

        private:
            Y_Disable_Assign(Filter);
        };

    }

}

#define Y_Ink_Filter(NAME,CLASS)           NAME, CLASS::Coeff, CLASS::Count
#define Y_Ink_Filter_Transpose(NAME,CLASS) NAME, TransposeOf, CLASS::Coeff, CLASS::Count

#endif // !Y_Ink_Filter_Included

