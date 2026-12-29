//! \file

#ifndef Y_Ink_Filter_Included
#define Y_Ink_Filter_Included 1

#include "y/object/counted.hpp"
#include "y/core/pool/cxx.hpp"
#include "y/pointer/auto.hpp"
#include "y/pointer/arc.hpp"
#include "y/ink/pixmap.hpp"
#include <iomanip>

namespace Yttrium
{
    namespace Ink
    {
        //______________________________________________________________________
        //
        //
        //! Helper to setup filter
        //
        //______________________________________________________________________
        enum FilterDirection
        {
            FilterStraight, //!< use filter coefficient (should be Y-direction)
            FilterTranspose //!< use transpose coefficients (should be X-direction)
        };

        //______________________________________________________________________
        //
        //
        //
        //! Core Filter
        //
        //
        //______________________________________________________________________
        class FilterCore : public CountedObject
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
            explicit FilterCore(const size_t numItems); //!< setup
            virtual ~FilterCore() noexcept; //!< cleanup

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________

            //! \param numItems (1+2*n)^2 \return n
            static unit_t GetDelta(const size_t numItems);



            const unit_t upper;  //!< max delta
            const unit_t lower;  //!< -upper
            const unit_t width;  //!< 1 + 2 * upper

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
        class Filter :  public FilterCore
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            typedef ArcPtr< Filter > Handle; //!< alias

            //__________________________________________________________________
            //
            //! single coefficient
            //__________________________________________________________________
            class Coef : public Object
            {
            public:
                typedef CxxPoolOf<Coef> Pool; //!< alias

                //! setup \param dx position \param cf value
                inline explicit Coef(const unit_t dx, const T cf) :
                Object(),
                delta(dx),
                value(cf),
                next(0)
                {}

                //! cleanup
                inline virtual ~Coef() noexcept {}

                const unit_t delta; //!< x-position
                const T      value; //!< value
                Coef *       next;  //!< for pool

            private:
                Y_Disable_Copy_And_Assign(Coef); //!< discarded
            };

            //__________________________________________________________________
            //
            //! single line
            //__________________________________________________________________
            class Line : public Object, public Coef::Pool
            {
            public:

                //! setup \param dy y-position
                inline explicit Line(const unit_t dy) noexcept :
                Object(),
                Coef::Pool(),
                delta(dy),
                next(0)
                {
                }

                //! cleanup
                inline virtual ~Line() noexcept {}

                const unit_t delta; //!< y-position
                Line *       next;  //!< for pool

            private:
                Y_Disable_Copy_And_Assign(Line); //!< discarde
            };


            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________


            //! setup and compile coefficients
            /**
             \param coeff compatible coefficients
             \param count compatible count
             \param dir   direction to build for
             */
            template <typename U>
            inline explicit Filter(const U * const       coeff,
                                   const size_t          count,
                                   const FilterDirection dir) :
            FilterCore(count),
            lines()
            {
                assert(coeff);
                const U& (*Get)(const U* const, const unit_t, const unit_t, const unit_t) = GetStraight<U>;
                switch(dir)
                {
                    case FilterStraight:  Get = GetStraight<U>;  break;
                    case FilterTranspose: Get = GetTranspose<U>; break;
                }

                const unit_t w = width;
                for(unit_t j=0,dy=lower;j<w;++j,++dy)
                {
                    AutoPtr<Line> line = new Line(dy);
                    for(unit_t i=0,dx=lower;i<w;++i,++dx)
                    {
                        const U &cf = Get(coeff,i,j,w); if(!cf) continue;
                        line->stash( new Coef(dx,cf) );
                    }
                    if(!line->size) continue;
                    Coerce(lines).stash( line.yield() );
                }

            }



            //! cleanup
            inline virtual ~Filter() noexcept {}



            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________


            //! display content \param os output stream \param fmt optional field format width
            inline void display(std::ostream &os, const unsigned fmt=2) const
            {
                for(const Line *line=lines.head;line;line=line->next)
                {
                    os << "dy=" << std::setw(2) << line->delta << ':';
                    for(const Coef *coef=line->head;coef;coef=coef->next)
                    {
                        os<< " [" << std::setw(2) << coef->delta << "]=" << std::setw(fmt) << coef->value;
                    }
                    os << std::endl;
                }
            }

            //! apply filter around a pixel
            /**
             \param source source pixmap
             \param x x position
             \param y y position
             \return filter result
             */
            template <typename U>
            inline T apply(const Pixmap<U> &source,
                           const unit_t     x,
                           const unit_t     y) const
            {
                T res = 0;
                for(const Line *line=lines.head;line;line=line->next)
                {
                    const typename Pixmap<U>::Row &src = source[y+line->delta];
                    for(const Coef *coef=line->head;coef;coef=coef->next)
                        res += coef->value * (T) src[x+coef->delta];
                }
                return res;
            }


            //! appy filter on a tile
            /**
             \param tile working tile
             \param target target pixmap
             \param source source pixmap
             */
            template <typename V, typename U>
            inline void apply(const Tile      & tile,
                              Pixmap<V>       & target,
                              const Pixmap<U> & source) const
            {
                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment                 s   = tile[k];
                    const unit_t                  y   = s.start.y;
                    typename Pixmap<V>::Row     & tgt = target(y);
                    for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                        tgt(x) = (V) compute(source,x,y);
                }
            }


            //__________________________________________________________________
            //
            //
            // Members
            //
            //__________________________________________________________________
            const CxxPoolOf<Line> lines; //!< compiled lines

        private:
            Y_Disable_Copy_And_Assign(Filter); //!< discarded

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
            template <typename U> static inline
            const U & GetStraight(const U * coeff, const unit_t i, const unit_t j, const unit_t w) noexcept
            {
                assert(coeff);
                return coeff[j*w+i];
            }

            template <typename U> static inline
            const U & GetTranspose(const U * coeff, const unit_t i, const unit_t j, const unit_t w) noexcept
            {
                assert(coeff);
                return coeff[i*w+j];
            }
#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)
        };


    }

}

#define Y_Ink_Filter_Straight(CLASS)  CLASS::Coeff, CLASS::Count, Yttrium::Ink::FilterStraight  //!< helper
#define Y_Ink_Filter_Transpose(CLASS) CLASS::Coeff, CLASS::Count, Yttrium::Ink::FilterTranspose //!< helper



#endif // !Y_Ink_Filter_Included

