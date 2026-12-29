
//! \file

#ifndef Y_Ink_Broker_Included
#define Y_Ink_Broker_Included 1

#include "y/ink/area.hpp"
#include "y/concurrent/splitting/tiles2d.hpp"
#include "y/concurrent/api/engine.hpp"
#include "y/core/min.hpp"
#include "y/core/max.hpp"

namespace Yttrium
{
    namespace Ink
    {
        typedef Concurrent::Engine                     Engine;  //!< alias
        typedef Concurrent::Splitting::Tile2D<unit_t>  Tile;    //!< alias
        typedef Concurrent::Splitting::Tiles2D<unit_t> Tiles;   //!< alias
        typedef Tile::Segment                          Segment; //!< alias

        //______________________________________________________________________
        //
        //
        //
        //! Broker for tiled operations
        //
        //
        //______________________________________________________________________
        class Broker : public Engine, public Tiles
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            typedef Concurrent::Context Context; //!< alias

            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
            explicit Broker(const Engine &); //!< setup from existing engine
            virtual ~Broker() noexcept;      //!< cleanup

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________

            //! remap tiles to area metrics
            void map(const Area &) noexcept;


            //! test call on each tile
            void operator()(void);


            //__________________________________________________________________
            //
            //
            // Calling Function
            //
            //__________________________________________________________________

            //! function(tile,pixmap)
            template <typename PIXMAP,typename FUNCTION>
            inline void operator()(PIXMAP &pixmap, FUNCTION &function)
            {
                map(pixmap);
                Summon0<PIXMAP,FUNCTION> args = { &pixmap, &function };
                simd(&Broker::summonFunction<PIXMAP,FUNCTION>, args);
            }



            //! function(tile,pixmap,extra1)
            /**
             \param pixmap   source pixmap
             \param function function to apply on tile
             \param extra1   extra argument
             */
            template <
            typename PIXMAP,
            typename FUNCTION,
            typename EXTRA1>
            inline void operator()(PIXMAP &pixmap, FUNCTION &function, EXTRA1 &extra1)
            {
                map(pixmap);
                Summon1<PIXMAP,FUNCTION,EXTRA1> args = { &pixmap, &function, &extra1 };
                simd(& Broker::summonFunction<PIXMAP,FUNCTION,EXTRA1>, args);
            }

            //! function(tile,pixmap,extra1,extra1)
            /**
             \param pixmap   source pixmap
             \param function function to apply on tile
             \param extra1   first extra argument
             \param extra2   second extra argument
             */
            template <
            typename PIXMAP,
            typename FUNCTION,
            typename EXTRA1,
            typename EXTRA2>
            inline void operator()(PIXMAP &pixmap, FUNCTION &function, EXTRA1 &extra1, EXTRA2 &extra2)
            {
                map(pixmap);
                Summon2<PIXMAP,FUNCTION,EXTRA1,EXTRA2> args = { &pixmap, &function, &extra1, &extra2 };
                simd(& Broker::summonFunction<PIXMAP,FUNCTION,EXTRA1,EXTRA2>, args);
            }




            //__________________________________________________________________
            //
            //
            // Calling Object/Method
            //
            //__________________________________________________________________

            //! operation on pixmap without argument
            /**
             invoke host.meth(tile,pixmap)
             \param pixmap derived from Area
             \param host   host object
             \param meth   object method
             */
            template <
            typename PIXMAP,
            typename OBJECT,
            typename METHOD>
            inline void invoke(PIXMAP &pixmap, OBJECT &host, METHOD meth)
            {
                map(pixmap);
                Invoke0<PIXMAP,OBJECT,METHOD> args = { &pixmap, &host, meth };
                simd(& Broker::invoke_<PIXMAP,OBJECT,METHOD>, args);
            }

            //! operation on pixmap with argument
            /**
             call host.meth(tile,pixmap,source)
             \param pixmap derived from Area
             \param host   host object
             \param meth   object method
             \param source argument for method
             */
            template <
            typename PIXMAP,
            typename OBJECT,
            typename METHOD,
            typename SOURCE>
            inline void invoke(PIXMAP &pixmap, OBJECT &host, METHOD meth, SOURCE &source)
            {
                map(pixmap);
                Invoke1<PIXMAP,OBJECT,METHOD,SOURCE> args = { &pixmap, &host, meth, &source };
                simd(& Broker::invoke_<PIXMAP,OBJECT,METHOD,SOURCE>, args);
            }


            //! operation on pixmap with two argument
            /**
             call host.meth(tile,pixmap,source,extra1)
             \param pixmap derived from Area
             \param host   host object
             \param meth   object method
             \param source argument for method
             \param extra1 extra1 argument for method
             */
            template <
            typename PIXMAP,
            typename OBJECT,
            typename METHOD,
            typename SOURCE,
            typename EXTRA1>
            inline void invoke(PIXMAP &pixmap, OBJECT &host, METHOD meth, SOURCE &source, EXTRA1 &extra1)
            {
                map(pixmap);
                Invoke2<PIXMAP,OBJECT,METHOD,SOURCE,EXTRA1> args = { &pixmap, &host, meth, &source, &extra1 };
                simd(& Broker::invoke_<PIXMAP,OBJECT,METHOD,SOURCE,EXTRA1>, args);
            }

            //__________________________________________________________________
            //
            //
            // Helpers
            //
            //__________________________________________________________________

            //! \return max of all subdivisions, assuming stored local maxima
            template <typename T> inline
            T maxAs() const
            {
                size_t i = size();
                T      v = sub(i).as<T>();
                for(--i;i>0;--i) InSituMax(v, sub(i).as<T>() );
                return v;
            }

            //! \return max of all subdivisions, assuming stored local maxima
            template <typename T> inline
            T minAs() const
            {
                size_t i = size();
                T      v = sub(i).as<T>();
                for(--i;i>0;--i) InSituMin(v, sub(i).as<T>() );
                return v;
            }


        private:
            Y_Disable_Copy_And_Assign(Broker); //!< discarded
            const Point p0;                    //!< zero point

#include "y/ink/broker/summon.hxx"
#include "y/ink/broker/invoke.hxx"

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
            template <typename METH, typename ARGS>
            inline void simd(METH meth, ARGS &args)
            {
                assert(meth);
                Concurrent::SIMD & self  = **this;
                self(*this,meth,args);
            }
            void call(Context &);
            Lockable & sync_() noexcept;
#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)

        };
    }

}

#endif // !Y_Ink_Broker_Included

