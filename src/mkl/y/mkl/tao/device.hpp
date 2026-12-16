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
            typedef Concurrent::Splitting::UpperDiagonalTiles UDTS;    //!< alias

            typedef Tiles1D::Tile Tile1D;
            typedef Tiles2D::Tile Tile2D;
            typedef UDTS::Tile    UDT;

            //__________________________________________________________________
            //
            //
            // Tile per Tiles
            //
            //__________________________________________________________________
            typedef Tiles1D::Tile   Tile1D;  //!< alias
            typedef Tiles2D::Tile   Tile2D;  //!< alias
            typedef UDTS::Tile      UDT;     //!< alias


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
                Tiles1D & remapT1D(const size_t numRows)         noexcept;

                //! remap 2D tiles (preserved cache) \param metrics output metrics \return tiles2d
                Tiles2D & remapT2D(const MatrixMetrics &metrics) noexcept;

                //! remap UDTS (preserved cache) \param n dimension of the square matrix \return udts
                UDTS    &  remapUDT(const size_t n) noexcept;


                //______________________________________________________________
                //
                //
                // Wrappers
                //
                //______________________________________________________________

                template <typename> struct Choose;

                template <typename TILE,typename ARG1>
                struct Wrapper
                {
                    typedef void (*Proc)(TILE&,ARG1&);
                    struct         Args {
                        Proc   proc;
                        ARG1 * arg1;
                    };

                    static inline void Call(Concurrent::Context &ctx,
                                            Device              &dev,
                                            Args                &usr)
                    {
                        assert(usr.proc); assert(usr.arg1);
                        TILE &tile = Choose<TILE>::Get(ctx,dev);
                        ARG1 &arg1 = *usr.arg1;
                        usr.proc(tile,arg1);
                    }
                };


                template <typename ARG1>
                struct T1DWrapper
                {
                    typedef void (*Proc)(Tile1D&,ARG1&);
                    struct         Args
                    {
                        Proc  proc;
                        ARG1 *arg1;
                    };

                    static inline void Call(Concurrent::Context &ctx,
                                            Device              &dev,
                                            Args                &usr)
                    {
                        Tao::Tile1D &t    = dev.tiles1d[ctx.indx];
                        ARG1        &arg1 = *usr.arg1;
                        usr.proc(t,arg1);
                    }
                };



                template <typename ARG1>
                inline void t1d( void (*proc)(Tile1D &, ARG1 &), ARG1 &arg1)
                {
                    Concurrent::SIMD &simd = **this;
                    Tao::Device      &dev  = *this;
                    typename  T1DWrapper<ARG1>::Args args = { proc, &arg1 };
                    simd(T1DWrapper<ARG1>::Call,dev,args);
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
                UDTS    udts;    //!< for upper diagonal ops



            private:
                Y_Disable_Copy_And_Assign(Device); //!< discarded


            };

            template <> struct Device:: Choose<Tile1D>
            {
                static inline Tile1D & Get(Concurrent::Context &ctx,
                                           Device              &dev) noexcept
                {
                    return dev.tiles1d[ctx.indx];
                }
            };

            template <> struct Device:: Choose<Tile2D>
            {
                static inline Tile2D & Get(Concurrent::Context &ctx,
                                           Device              &dev) noexcept
                {
                    return dev.tiles2d[ctx.indx];
                }
            };

            template <> struct Device:: Choose<UDT>
            {
                static inline UDT & Get(Concurrent::Context &ctx,
                                        Device              &dev) noexcept
                {
                    return dev.udts[ctx.indx];
                }
            };


        }
    }
}

#endif // !Y_MKL_Tao_Device_Included
