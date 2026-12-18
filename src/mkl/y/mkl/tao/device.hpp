//! \file

#ifndef Y_MKL_Tao_Device_Included
#define Y_MKL_Tao_Device_Included 1

#include "y/concurrent/api/engine.hpp"
#include "y/concurrent/splitting/tiles1d.hpp"
#include "y/concurrent/splitting/tiles2d.hpp"
#include "y/concurrent/splitting/udts.hpp"
#include "y/cameo/addenda.hpp"
#include "y/container/matrix/metrics.hpp"

namespace Yttrium
{
    namespace MKL
    {
        namespace Tao
        {
            typedef Concurrent::Splitting::Scheme             Scheme; //!< alias

            //__________________________________________________________________
            //
            //
            // Defining Tiles
            //
            //__________________________________________________________________
            typedef Concurrent::Splitting::Tiles1D<size_t>    Tiles1D; //!< alias
            typedef Concurrent::Splitting::Tiles2D<size_t>    Tiles2D; //!< alias
            typedef Concurrent::Splitting::UpperDiagonalTiles UDTiles; //!< alias



            //__________________________________________________________________
            //
            //
            // Tile per Tiles
            //
            //__________________________________________________________________
            typedef Tiles1D::Tile   Tile1D;  //!< alias
            typedef Tiles2D::Tile   Tile2D;  //!< alias
            typedef UDTiles::Tile   UDTile;  //!< alias


            //__________________________________________________________________
            //
            //
            //
            //! Shared Memory and tiles management for a given SIMD
            //
            //
            //__________________________________________________________________
            class Device : public Concurrent::Engine
            {
            public:
                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________
                explicit Device(const Concurrent::Engine &); //!< setup from SIMD
                virtual ~Device() noexcept;                  //!< cleanup

                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________

                //! remap 1D tiles (preserved cache) \param numRows output number of rows \return tiles1d
                Tiles1D & remap1D(const size_t numRows)         noexcept;

                //! remap 2D tiles (preserved cache) \param metrics output metrics \return tiles2d
                Tiles2D & remap2D(const MatrixMetrics &metrics) noexcept;

                //! remap UDTiles (preserved cache) \param n dimension of the square matrix \return udtiles
                UDTiles & remapUD(const size_t n) noexcept;


                //______________________________________________________________
                //
                //
                // Wrappers to summon functions
                //
                //______________________________________________________________

                //! apply proc(tile,arg1) for each tile
                /**
                 \param proc procedure
                 \param arg1 argument
                 */
                template <typename TILE, typename ARG1>
                inline void operator()(void (*proc)(TILE &, ARG1 &), ARG1 &arg1)
                {
                    typedef Summon1<TILE,ARG1> Wrap;
                    Device           &   self = *this;
                    Concurrent::SIMD &   core = **this;
                    typename  Wrap::Args args = { proc, &arg1 };
                    core(Wrap::Call,self,args);
                }

                //! apply proc(tile,arg1,arg2) for each tile
                /**
                 \param proc procedure
                 \param arg1 first argument
                 \param arg2 second argument
                 */
                template <typename TILE, typename ARG1, typename ARG2>
                inline void operator()( void (*proc)(TILE &, ARG1 &, ARG2 &), ARG1 &arg1, ARG2 &arg2)
                {
                    typedef Summon2<TILE,ARG1,ARG2> Wrap;
                    Device           &   self = *this;
                    Concurrent::SIMD &   core = **this;
                    typename  Wrap::Args args = { proc, &arg1, &arg2 };
                    core(Wrap::Call,self,args);
                }

                //! apply proc(tile,arg1,arg2,arg3) for each tile
                /**
                 \param proc procedure
                 \param arg1 first argument
                 \param arg2 second argument
                 \param arg3 second argument
                 */
                template <typename TILE, typename ARG1, typename ARG2, typename ARG3>
                inline void operator()( void (*proc)(TILE &, ARG1 &, ARG2 &, ARG3 &), ARG1 &arg1, ARG2 &arg2, ARG3 &arg3)
                {
                    typedef Summon3<TILE,ARG1,ARG2,ARG3> Wrap;
                    Device           &   self = *this;
                    Concurrent::SIMD &   core = **this;
                    typename  Wrap::Args args = { proc, &arg1, &arg2, &arg3 };
                    core(Wrap::Call,self,args);
                }

                //______________________________________________________________
                //
                //
                // Wrappers to invoke methods
                //
                //______________________________________________________________

                //! invoke host.method(tile1d)
                template <typename OBJECT,typename METHOD>
                inline void invoke1D(OBJECT &host, METHOD meth)
                {
                    invoke<Tile1D,OBJECT,METHOD>(host,meth);
                }

                //! invoke host.method(tile2d)
                template <typename OBJECT,typename METHOD>
                inline void invoke2D(OBJECT &host, METHOD meth)
                {
                    invoke<Tile2D,OBJECT,METHOD>(host,meth);
                }

                //! invoke host.method(udtile)
                template <typename OBJECT,typename METHOD>
                inline void invokeUD(OBJECT &host, METHOD meth)
                {
                    invoke<UDTile,OBJECT,METHOD>(host,meth);
                }


                //! invoke host.method(tile1d,arg1)
                template <typename OBJECT,typename METHOD, typename ARG1>
                inline void invoke1D(OBJECT &host, METHOD meth, ARG1 &arg1)
                {
                    invoke<Tile1D,OBJECT,METHOD>(host,meth,arg1);
                }

                //! invoke host.method(tile2d,arg1)
                template <typename OBJECT,typename METHOD, typename ARG1>
                inline void invoke2D(OBJECT &host, METHOD meth, ARG1 &arg1)
                {
                    invoke<Tile2D,OBJECT,METHOD>(host,meth,arg1);
                }


                //! invoke host.method(udtile,arg1)
                template <typename OBJECT,typename METHOD, typename ARG1>
                inline void invokeUD(OBJECT &host, METHOD meth, ARG1 &arg1)
                {
                    invoke<UDTile,OBJECT,METHOD>(host,meth,arg1);
                }

                //! invoke host.method(tile1d,arg1,arg2)
                template <typename OBJECT,typename METHOD, typename ARG1, typename ARG2>
                inline void invoke1D(OBJECT &host, METHOD meth, ARG1 &arg1, ARG2 &arg2)
                {
                    invoke<Tile1D,OBJECT,METHOD>(host,meth,arg1,arg2);
                }

                //! invoke host.method(tile2d,arg1,arg2)
                template <typename OBJECT,typename METHOD, typename ARG1, typename ARG2>
                inline void invoke2D(OBJECT &host, METHOD meth, ARG1 &arg1, ARG2 &arg2)
                {
                    invoke<Tile2D,OBJECT,METHOD>(host,meth,arg1,arg2);
                }

                //! invoke host.method(udtile,arg1,arg2)
                template <typename OBJECT,typename METHOD, typename ARG1, typename ARG2>
                inline void invokeUD(OBJECT &host, METHOD meth, ARG1 &arg1, ARG2 &arg2)
                {
                    invoke<UDTile,OBJECT,METHOD>(host,meth,arg1,arg2);
                }


                //______________________________________________________________
                //
                //
                // Members
                //
                //______________________________________________________________
                //! holds SHARED local memory
                /**
                 attaching resources to some tiles automatically attachs
                 them to the other tiles
                 */
                Scheme  scheme;
                Tiles1D tiles1d; //!< for vector/vector, matrix/vector ops
                Tiles2D tiles2d; //!< for matrix/matrix ops
                UDTiles udtiles; //!< for upper diagonal ops



            private:
                Y_Disable_Copy_And_Assign(Device); //!< discarded
                template <typename> struct Choose;
#include        "y/mkl/tao/device/summon.hxx"
#include        "y/mkl/tao/device/invoke.hxx"

            };

            
#include "y/mkl/tao/device/choose.hxx"

        }
    }
}

#endif // !Y_MKL_Tao_Device_Included
