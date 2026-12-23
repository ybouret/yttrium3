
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
        //______________________________________________________________________
        //
        //
        //! Filter 2D Layout
        //
        //______________________________________________________________________
        typedef Field::Layout2D FilterLayout;


        //______________________________________________________________________
        //
        //
        //
        //! Core Filter
        //
        //
        //______________________________________________________________________
        class FilterCore
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            static const char * const CallSign; //!< "Ink::Filter"

            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
            explicit FilterCore() noexcept; //!< setup
            virtual ~FilterCore() noexcept; //!< cleanup

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________

            //! \param numItems (1+2n)^2 \return (-n,-n) to (n,n)
            static FilterLayout GetLayout(const size_t numItems);


        private:
            Y_Disable_Copy_And_Assign(FilterCore); //!< discarded
        };

        //______________________________________________________________________
        //
        //
        //
        //! Filter
        //
        //
        //______________________________________________________________________
        template <typename T>
        class Filter : public Field::In2D<T>,  public FilterCore
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            typedef Field::In2D<T>                      FieldType; //!< alias
            typedef Keyed<const String, ArcPtr<Filter>> Handle;    //!< alias
            using FieldType::lower;
            using FieldType::upper;


            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________

            //! setup
            /**
             \param fname filter name
             \param coeff compatible coefficients
             \param count comptible count
             */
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

            //! setup with transpose matrix
            /**
             \param fname filter name
             \param coeff compatible coefficients
             \param count comptible count
             */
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



            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________


            //! display content \param os output stream
            inline void display(std::ostream &os) const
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
            }


            const unit_t positiveDelta; //!< lower bound
            const unit_t negativeDelta; //!< upper bound

        private:
            Y_Disable_Assign(Filter); //!< discarded
        };


    }

}

#define Y_Ink_Filter(NAME,CLASS)           NAME, CLASS::Coeff, CLASS::Count               //!< helper
#define Y_Ink_Filter_Transpose(NAME,CLASS) NAME, TransposeOf, CLASS::Coeff, CLASS::Count  //!< helper

#endif // !Y_Ink_Filter_Included

