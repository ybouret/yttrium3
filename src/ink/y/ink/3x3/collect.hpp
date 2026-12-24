//! \file

#ifndef Y_Ink_3x3_Collect_Included
#define Y_Ink_3x3_Collect_Included 1

#include "y/ink/pixmap.hpp"
#include "y/container/cxx/array.hpp"
#include "y/core/min.hpp"
#include "y/core/max.hpp"
#include "y/core/hsort.hpp"

namespace Yttrium
{
    namespace Ink
    {

        class Metrics3x3
        {
        public:
            static const unit_t Width  = 3;
            static const unit_t Count  = Width*Width;
            static const unit_t Median = Count/2;

            explicit Metrics3x3() noexcept;
            virtual ~Metrics3x3() noexcept;

        private:
            Y_Disable_Copy_And_Assign(Metrics3x3);
        };

        

        template <typename T>
        class Collect3x3 : public Metrics3x3, public CxxArray<T>
        {
        public:

            typedef CxxArray<T> Array;

            inline explicit Collect3x3() :
            Metrics3x3(),
            Array(Count)
            {
            }
            
            inline virtual ~Collect3x3() noexcept {}


            template <typename U>
            void operator()(const Pixmap<U> &source,
                            const unit_t     x,
                            const unit_t     y)
            {
                assert(source.contains(x,y));

                Array &      data = *this;
                size_t       i    = 0;
                const unit_t xm   = x-1;
                const unit_t xp   = x+1;
                {
                    const typename Pixmap<U>::Row &src = source[y-1];
                    data[++i] = src[xm];
                    data[++i] = src(x);
                    data[++i] = src[xp];
                }

                {
                    const typename Pixmap<U>::Row &src = source(y);
                    data[++i] = src[xm];
                    data[++i] = src(x);
                    data[++i] = src[xp];
                }

                {
                    const typename Pixmap<U>::Row &src = source[y+1];
                    data[++i] = src[xm];
                    data[++i] = src(x);
                    data[++i] = src[xp];
                }

                assert(Count==i);
            }

            inline T getMin() const
            {
                const Array &data = *this;
                T res = data[Count];
                for(size_t i=Count-1;i>0;--i)
                    InSituMin(res,data[i]);
                return res;
            }

            inline T getMax() const
            {
                const Array &data = *this;
                T res = data[Count];
                for(size_t i=Count-1;i>0;--i)
                    InSituMax(res,data[i]);
                return res;
            }

            inline Collect3x3 & sort() {
                Core::HSort::Increasing( &(*this)[1], Count);
            }

            inline T getMedian()
            {
                return sort()[Median];
            }



            template <typename U, typename V, typename METHOD> inline
            void operator()(Broker          & broker,
                            Pixmap<U>       & target,
                            const Pixmap<V> & source,
                            METHOD            method)
            {
                typedef Run<U,V,METHOD> Stub;
                Stub stub = { this, &source, method };
                broker.invoke(target, stub,  & Stub::call);
            }

            template <typename U, typename V> inline
            void erode(Broker          & broker,
                       Pixmap<U>       & target,
                       const Pixmap<V> & source)
            {
                Collect3x3 &self = *this;
                self(broker,target,source, & Collect3x3::getMin);
            }


            template <typename U, typename V> inline
            void close(Broker          & broker,
                       Pixmap<U>       & target,
                       const Pixmap<V> & source)
            {
                Collect3x3 &self = *this;
                self(broker,target,source, & Collect3x3::getMax);
            }


        private:
            Y_Disable_Copy_And_Assign(Collect3x3);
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
                assert( target.gotSameWxH(source) );
                assert(method);

                Collect3x3 &self = *this;
                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment                  s   = tile[k];
                    const unit_t                   y   = s.start.y;
                    typename Pixmap<U>::Row       &tgt = target(y);
                    for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                    {
                        self(source,x,y);
                        tgt(x) = (self.*method)();
                    }
                }
            }

        };

    }
}

#endif // !Y_Ink_3x3_Collect_Included
