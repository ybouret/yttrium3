//! \file

#ifndef Y_Ink_Edges_Gradient_Included
#define Y_Ink_Edges_Gradient_Included 1

#include "y/ink/filters.hpp"
#include "y/ink/histogram.hpp"
#include "y/ink/region.hpp"

namespace Yttrium
{
    namespace Ink
    {
        typedef Pixmap<float>   GradMap; //!< Gradient Intensity Map
        typedef Pixmap<uint8_t> LMO_Map; //!< Local Maxima Only  Map


        //______________________________________________________________________
        //
        //
        //
        //! Image Gradient Computations
        //
        //
        //______________________________________________________________________
        class Gradient : public GradMap
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definition
            //
            //__________________________________________________________________
            typedef V2D<Type>                    Vertex;        //!< alias
            typedef Pixmap<Vertex>               Vertices;      //!< alias
            typedef Filter<Type>                 FilterType;    //!< alias
            typedef Filters<Type>                FiltersType;   //!< alias
            typedef typename FiltersType::Handle FiltersHandle; //!< alias
            typedef Histogram::freq_t            freq_t;        //!< alias
            static const uint8_t                 None = 0;      //!< below lower threshold
            static const uint8_t                 Weak = 127;    //!< between thresholds
            static const uint8_t                 Full = 255;    //!< above upper threshold


            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
            explicit Gradient(const unit_t W, const unit_t H); //!< setup \param W width \param H height
            virtual ~Gradient() noexcept;                      //!< cleanup

            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________

            //! compute gradient and gmax
            /**
             \param pxm    source pixmap
             \param broker broker
             \param fh     filters handle
             */
            template <typename U>
            inline void of(const Pixmap<U>     & pxm,
                           Broker              & broker,
                           const FiltersHandle & fh)
            {
                //--------------------------------------------------------------
                // sanity check
                //--------------------------------------------------------------
                assert(gotSameDimensionsThan(pxm));

                //--------------------------------------------------------------
                // prepare broker
                //--------------------------------------------------------------
                broker.map(*this);
                broker.ensureLocalCaches( Histogram::MemoryForBins );

                //--------------------------------------------------------------
                // compute per tile
                //--------------------------------------------------------------
                broker.invoke(pxm, *this, & Gradient:: compute<U>, fh );

                //--------------------------------------------------------------
                // reduction to get max
                //--------------------------------------------------------------
                gmax = broker.maxAs<Type>();
            }

            //! keep local maxima only and compute their histogram
            /**
             \param broker broker
             \param lmo    local maxima only map
             \param H       output histogram
             */
            uint8_t keepLocalMaxima(Broker    & broker,
                                    LMO_Map   & lmo,
                                    Histogram & H);

            //! apply thresholding to local maxima
            /**
             \param broker broker
             \param lmo    local maxima map
             \param lower  lower threshold
             \param upper  upper threshold
             */
            void    threshold(Broker      & broker,
                              LMO_Map     & lmo,
                              const uint8_t lower,
                              const uint8_t upper);




            //__________________________________________________________________
            //
            //
            // Members
            //
            //__________________________________________________________________
            Vertices        vtx;    //!< gradient direction
            Type            gmax;   //!< max gradient value
            Region          region; //!< active region
            ConstType       zero;   //!< zero
            ConstType       half;   //!< 1/2
            ConstType       _256;   //!< 256
            const Vertex    zvtx;   //!< (0,0)

        private:
            Y_Disable_Copy_And_Assign(Gradient); //!< discarded

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
            template <typename T>
            inline void compute(Tile &tile, const Pixmap<T> &pxm, const FiltersHandle &fh)
            {
                Type             & local_gmax = (tile.as<Type>() = zero);
                const FilterType & fx         = *(fh->Fx);
                const FilterType & fy         = *(fh->Fy);

                for(unit_t k=tile.span;k>0;--k)
                {
                    const Segment     s   = tile[k];
                    const unit_t      y   = s.start.y;
                    Vertices::Row   & v_y = vtx(y);
                    Row             & g_y = (*this)(y);
                    for(unit_t x=s.start.x,i=s.width;i>0;--i,++x)
                    {
                        ConstType dx  = fx.apply(pxm,x,y);
                        ConstType dy  = fy.apply(pxm,x,y);
                        ConstType g2  = dx*dx + dy*dy;

                        if(g2<=zero)
                            v_y(x) = zvtx;
                        else
                        {
                            ConstType g = MKL::Sqrt<Type>(g2);
                            InSituMax(local_gmax,g_y(x) = g);
                            v_y(x) = Vertex(dx/g,dy/g);
                        }
                    }
                }
            }

            template <typename T> static void LDZ(T &pixel) { pixel = 0; }
            void keepLMO(Tile &, LMO_Map&);
            void codeLMO(Tile &, LMO_Map&, const uint8_t &, const uint8_t &);

#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)
        };

    }
}

#endif // !Y_Ink_Edges_Gradient_Included

