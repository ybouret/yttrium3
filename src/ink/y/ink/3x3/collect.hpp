//! \file

#ifndef Y_Ink_3x3_Collect_Included
#define Y_Ink_3x3_Collect_Included 1

#include "y/ink/pixmap.hpp"
#include "y/core/min.hpp"
#include "y/core/max.hpp"
#include "y/core/hsort.hpp"

namespace Yttrium
{
    namespace Ink
    {

        //______________________________________________________________________
        //
        //
        //
        //! metrics for 3x3 operations
        //
        //
        //______________________________________________________________________
        class Metrics3x3
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            static const unit_t Width  = 3;            //!< width
            static const unit_t Count  = Width*Width;  //!< count
            static const unit_t Median = Count/2;      //!< median position

            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
            explicit Metrics3x3() noexcept; //!< setup
            virtual ~Metrics3x3() noexcept; //!< cleanup

        private:
            Y_Disable_Copy_And_Assign(Metrics3x3); //!< discarded
        };


        //______________________________________________________________________
        //
        //
        //
        //! Collect 3x3 operations
        //
        //
        //______________________________________________________________________
        template <typename T>
        class Collect3x3 : public Metrics3x3
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            static const size_t RequiredBytes = sizeof(T) * Count; //!< bytes for operations

            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
            inline explicit Collect3x3() : Metrics3x3() {} //!< setup
            inline virtual ~Collect3x3() noexcept       {} //!< cleanup


            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________

            //! entry point for this->method(tile)
            /**
             \param broker broker
             \param target target pixmap
             \param source source pixmap
             \param method one of this methods
             */
            template <typename U, typename V, typename METHOD> inline
            void operator()(Broker          & broker,
                            Pixmap<U>       & target,
                            const Pixmap<V> & source,
                            METHOD            method)
            {
                assert(target.gotSameDimensionsThan(source));
                typedef Run<U,V,METHOD> Stub;
                Stub stub = { this, &source, method };
                broker.map(target);
                broker.ensureLocalCaches(RequiredBytes);
                broker.invoke(target, stub,  & Stub::call);
            }

            //! erode source into target
            /**
             \param broker broker
             \param target target pixmap
             \param source source pixmap
             */
            template <typename U, typename V> inline
            void erode(Broker          & broker,
                       Pixmap<U>       & target,
                       const Pixmap<V> & source)
            {
                Collect3x3 &self = *this;
                self(broker,target,source, & Collect3x3::getMin);
            }

            //! dilate source into target
            /**
             \param broker broker
             \param target target pixmap
             \param source source pixmap
             */
            template <typename U, typename V> inline
            void dilate(Broker          & broker,
                        Pixmap<U>       & target,
                        const Pixmap<V> & source)
            {
                Collect3x3 &self = *this;
                self(broker,target,source, & Collect3x3::getMax);
            }

            //! despeckle source into target
            /**
             \param broker broker
             \param target target pixmap
             \param source source pixmap
             */
            template <typename U, typename V> inline
            void despeckle(Broker          & broker,
                           Pixmap<U>       & target,
                           const Pixmap<V> & source)
            {
                Collect3x3 &self = *this;
                self(broker,target,source, & Collect3x3::getMedian);
            }

            //! close source into target
            /**
             \param broker broker
             \param target target pixmap
             \param source source pixmap
             \param tmp    temporary pixmap
             */
            template <typename U, typename V> inline
            void close(Broker          & broker,
                       Pixmap<U>       & target,
                       const Pixmap<V> & source,
                       Pixmap<U>       & tmp)
            {
                dilate(broker,tmp,source);
                erode(broker,target,tmp);
            }

            //! open source into target
            /**
             \param broker broker
             \param target target pixmap
             \param source source pixmap
             \param tmp    temporary pixmap
             */
            template <typename U, typename V> inline
            void open(Broker          & broker,
                      Pixmap<U>       & target,
                      const Pixmap<V> & source,
                      Pixmap<U>       & tmp)
            {
                erode(broker,tmp,source);
                dilate(broker,target,tmp);
            }


        private:
            Y_Disable_Copy_And_Assign(Collect3x3); //!< discarded

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
            //! load data on allocated tile
            template <typename U>
            void operator()(Tile            &tile,
                            const Pixmap<U> &source,
                            const unit_t     x,
                            const unit_t     y)
            {
                assert(source.contains(x,y));
                assert(tile.entry);
                assert(tile.bytes>=RequiredBytes);

                T *          data = static_cast<T *>(tile.entry);
                const unit_t xm   = x-1;
                const unit_t xp   = x+1;
                {
                    const typename Pixmap<U>::Row &src = source[y-1];
                    *(data++) = src[xm];
                    *(data++) = src(x);
                    *(data++) = src[xp];
                }

                {
                    const typename Pixmap<U>::Row &src = source(y);
                    *(data++) = src[xm];
                    *(data++) = src(x);
                    *(data++) = src[xp];
                }

                {
                    const typename Pixmap<U>::Row &src = source[y+1];
                    *(data++) = src[xm];
                    *(data++) = src(x);
                    *(data++) = src[xp];
                }

            }

            inline T getMin(const Tile &tile) const
            {
                assert(tile.entry);
                assert(tile.bytes>=RequiredBytes);
                const T * data = static_cast<const T *>(tile.entry);
                T         res = *(data++);
                for(size_t i=Count-1;i>0;--i)
                    InSituMin(res,*(data++));
                return res;
            }

            inline T getMax(const Tile &tile) const
            {
                assert(tile.entry);
                assert(tile.bytes>=RequiredBytes);
                const T * data = static_cast<const T *>(tile.entry);
                T         res = *(data++);
                for(size_t i=Count-1;i>0;--i)
                    InSituMax(res,*(data++));
                return res;
            }


            inline T getMedian(Tile &tile)
            {
                assert(tile.entry);
                assert(tile.bytes>=RequiredBytes);
                T * data = static_cast<T *>(tile.entry);
                Core::HSort::Increasing(data,Count);
                return data[Median];
            }

            template <typename U, typename V, typename METHOD>
            struct Run
            {
                Collect3x3      * object;
                const Pixmap<V> * source;
                METHOD            method;

                inline void call(Tile &tile, Pixmap<U> &target)
                {
                    assert(object); assert(source); assert(method);
                    object->run(tile,target,*source,method);
                }
            };

            template <typename U, typename V, typename METHOD> inline
            void run(Tile            & tile,
                     Pixmap<U>       & target,
                     const Pixmap<V> & source,
                     METHOD            method)
            {
                assert( target.gotSameDimensionsThan(source) );
                assert(method);

                Collect3x3 &self = *this;
                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment                  s   = tile[k];
                    const unit_t                   y   = s.start.y;
                    typename Pixmap<U>::Row       &tgt = target(y);
                    for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                    {
                        self(tile,source,x,y);
                        tgt(x) = (self.*method)(tile);
                    }
                }
            }
#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)

        };

    }
}

#endif // !Y_Ink_3x3_Collect_Included
