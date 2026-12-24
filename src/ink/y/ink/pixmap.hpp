
//! \file

#ifndef Y_Ink_Pixmap_Included
#define Y_Ink_Pixmap_Included 1

#include "y/ink/bitmap.hpp"
#include "y/ink/broker.hpp"
#include "y/type/destruct.hpp"
#include "y/check/static.hpp"
#include "y/hide.hpp"

namespace Yttrium
{
    namespace Ink
    {
        //______________________________________________________________________
        //
        //
        //
        //! Pixel map
        //
        //
        //______________________________________________________________________
        template <typename T>
        class Pixmap : public Bitmap
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            Y_Args_Declare(T,Type); //!< aliases

            //__________________________________________________________________
            //
            //! data row, matching Bitrow
            //__________________________________________________________________
            class Row
            {
                private: Type * const   p; //!< first item address
                public:  const ZeroFlux f; //!< zero-flux

                //! \param i index \return zero-flux item
                inline Type & operator[](const unit_t i) noexcept {
                    return p[ f[i] ];
                }

                //! \param i index \return zero-flux item
                inline ConstType & operator[](const unit_t i) const noexcept {
                    return p[ f[i] ];
                }

                //! \param i index \return direct item
                inline Type & operator()(const unit_t i) noexcept {
                    assert(i>=0); assert(i<f.count); return p[i];
                }

                //! \param i index \return direct item
                inline ConstType & operator()(const unit_t i) const noexcept {
                    assert(i>=0); assert(i<f.count); return p[i];
                }



            private:
                Y_Disable_Copy_And_Assign(Row); //!< discarded
                Row() noexcept;                 //!< discarded
                ~Row() noexcept;                //!< discarded
            };

            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________

            //! setup with default type constructor
            /**
             \param W width
             \param H height
             */
            inline explicit Pixmap(const unit_t W, const unit_t H) :
            Bitmap(W,H,sizeof(T), CTor, DTor),
            row( Hide::Cast<Row>(row_) )
            {
                Y_STATIC_CHECK(sizeof(Row)==sizeof(Bitrow),BadRowSize);
            }

            //! cleanup
            inline virtual ~Pixmap() noexcept
            {
            }


            //! shared copy \param pxm source
            inline Pixmap(const Pixmap &pxm) noexcept :
            Bitmap(pxm),
            row( Hide::Cast<Row>(row_) )
            {
            }


            //! hard copy \param broker broker \param pxm source
            template <typename U>
            explicit Pixmap(Broker &broker, const CopyOf_ &, const Pixmap<U> &pxm) :
            Bitmap(pxm.w,pxm.h,sizeof(T), CTor, DTor),
            row( Hide::Cast<Row>(row_) )
            {
                (void)copy(broker,pxm);
            }


            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________

            //! \param j row index \return zero-flux row index
            inline Row & operator[](const unit_t j) noexcept {
                return row[ zfy[j] ];
            }

            //! \param j row index \return zero-flux row index
            inline const Row & operator[](const unit_t j) const noexcept {
                return row[ zfy[j] ];
            }

            //! \param p vertex \return zero-flux pixel access
            inline Type & operator[](const Vertex &p) noexcept
            {
                return (*this)[p.y][p.x];
            }

            //! \param p vertex \return zero-flux pixel access
            inline ConstType & operator[](const Vertex &p) const noexcept
            {
                return (*this)[p.y][p.x];
            }

            //! \param j row index \return direct row index
            inline Row & operator()(const unit_t j) noexcept {
                assert(j>=0); assert(j<h); return row[j];
            }

            //! \param j row index \return direct row index
            inline const Row & operator()(const unit_t j) const noexcept {
                assert(j>=0); assert(j<h); return row[j];
            }

            //! \param p vertex \return direct pixel access
            inline Type & operator()(const Vertex &p) noexcept
            {
                return (*this)(p.y)(p.x);
            }

            //! \param p vertex \return direct pixel access
            inline ConstType & operator()(const Vertex &p) const noexcept
            {
                return (*this)(p.y)(p.x);
            }

            //! pixel wise comparison \param rhs compatible pixmap \return true iff all pixels match
            template <typename U> inline
            bool isEqualTo(const Pixmap<U> &rhs) const
            {
                if(w!=rhs.w) return false;
                if(h!=rhs.h) return false;

                for(unit_t j=0;j<h;++j)
                {
                    const Row                     & L = row[j];
                    const typename Pixmap<U>::Row & R = rhs(j);
                    for(unit_t i=0;i<w;++i)
                        if( L(i) != R(i) ) return false;
                }

                return true;
            }


            //! copy \param broker broker \param pxm source \return *this
            template <typename U> inline
            Pixmap<T> & copy(Broker &broker, const Pixmap<U> &pxm)
            {
                assert(gotSameDimensionsThan(pxm));
                broker.invoke(*this, *this, & Pixmap<T>::copyProc<U>, pxm);
                return *this;
            }

            //! set \param broker broker \param source pixel value \return *this*
            template <typename U> inline
            Pixmap<T> & ld(Broker &broker, U &source)
            {
                broker(*this, *this, & Pixmap<T>::ldProc<U>, source);
                return *this;
            }


        private:
            Y_Disable_Assign(Pixmap); //!< discarded
            Row * const row;          //!< inner rows

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
            static inline void CTor(void *addr) {
                assert(addr);
                new (addr) MutableType();
            }

            static inline void DTor(void *addr) noexcept
            {
                assert(addr);
                Destruct( static_cast<MutableType *>(addr) );
            }

            template <typename U>
            inline void copyProc(const Tile &tile, Pixmap<T> &target, const Pixmap<U> &source)
            {
                assert(this == &target);
                assert(target.gotSameDimensionsThan(source));
                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment                   seg = tile[k];
                    const unit_t                    y   = seg.start.y;
                    Pixmap<T>::Row                & tgt = target(y);
                    const typename Pixmap<U>::Row & src = source(y);
                    for(unit_t x=seg.start.x,i=seg.width;i>0;--i,++x)
                    {
                        tgt(x) = src(x);
                    }
                }
            }

            template <typename U>
            inline void ldProc(const Tile &tile, Pixmap<T> &target, const U &source)
            {
                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment                   seg = tile[k];
                    const unit_t                    y   = seg.start.y;
                    Pixmap<T>::Row                & tgt = target(y);
                    for(unit_t x=seg.start.x,i=seg.width;i>0;--i,++x)
                    {
                        tgt(x) = source;
                    }
                }
            }

#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)
        };

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
        template <typename T, typename U>
        bool operator==(const Pixmap<T> &lhs, const Pixmap<U> &rhs)
        {
            return lhs.isEqualTo(rhs);
        }

        template <typename T, typename U>
        bool operator!=(const Pixmap<T> &lhs, const Pixmap<U> &rhs)
        {
            return !lhs.isEqualTo(rhs);
        }
#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)

    }

}

#endif // !Y_Ink_Pixmap_Included

