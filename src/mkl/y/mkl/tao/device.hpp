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

                //! apply proc(tile,arg1) for each tile
                /**
                 \param proc procedure
                 \param arg1 argument
                 */
                template <typename TILE, typename ARG1>
                inline void operator()(void (*proc)(TILE &, ARG1 &), ARG1 &arg1)
                {
                    std::cerr << "Call With 1 argument" << std::endl;
                    typedef Wrapper1<TILE,ARG1> Wrap;
                    Device           &   self = *this;
                    Concurrent::SIMD &   core = **this;
                    typename  Wrap::Args args = { proc, &arg1 };
                    std::cerr << "self.para=" << self.scheme.parallelism << std::endl;
                    std::cerr << "core.size=" << core.size() << std::endl;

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
                    typedef Wrapper2<TILE,ARG1,ARG2> Wrap;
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
                    typedef Wrapper3<TILE,ARG1,ARG2,ARG3> Wrap;
                    Device           &   self = *this;
                    Concurrent::SIMD &   core = **this;
                    typename  Wrap::Args args = { proc, &arg1, &arg2, &arg3 };
                    core(Wrap::Call,self,args);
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

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
                template <typename> struct Choose;

                template <typename TILE,typename ARG1>
                struct Wrapper1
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
                        std::cerr << "Call1: ctx=" << ctx << ", dev=" << dev.scheme.parallelism << std::endl;
                        assert(usr.proc); assert(usr.arg1);
                        TILE &tile = Choose<TILE>::Get(ctx,dev);
                        ARG1 &arg1 = *usr.arg1;
                        usr.proc(tile,arg1);
                    }
                };

                template <typename TILE,typename ARG1,typename ARG2>
                struct Wrapper2
                {
                    typedef void (*Proc)(TILE&,ARG1&,ARG2&);
                    struct         Args {
                        Proc   proc;
                        ARG1 * arg1;
                        ARG2 * arg2;
                    };

                    static inline void Call(Concurrent::Context &ctx,
                                            Device              &dev,
                                            Args                &usr)
                    {
                        assert(usr.proc); assert(usr.arg1); assert(usr.arg2);
                        TILE &tile = Choose<TILE>::Get(ctx,dev);
                        ARG1 &arg1 = *usr.arg1;
                        ARG2 &arg2 = *usr.arg2;
                        usr.proc(tile,arg1,arg2);
                    }
                };

                template <typename TILE,typename ARG1,typename ARG2,typename ARG3>
                struct Wrapper3
                {
                    typedef void (*Proc)(TILE&,ARG1&,ARG2&,ARG3&);
                    struct         Args {
                        Proc   proc;
                        ARG1 * arg1;
                        ARG2 * arg2;
                        ARG3 * arg3;
                    };

                    static inline void Call(Concurrent::Context &ctx,
                                            Device              &dev,
                                            Args                &usr)
                    {
                        assert(usr.proc); assert(usr.arg1); assert(usr.arg2); assert(usr.arg3);
                        TILE &tile = Choose<TILE>::Get(ctx,dev);
                        ARG1 &arg1 = *usr.arg1;
                        ARG2 &arg2 = *usr.arg2;
                        ARG3 &arg3 = *usr.arg3;
                        usr.proc(tile,arg1,arg2,arg3);
                    }
                };



#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)


            };

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
            template <> struct Device:: Choose<Tile1D>
            {
                static inline Tile1D & Get(Concurrent::Context &ctx,
                                           Device              &dev) noexcept
                {
                    std::cerr << "parallel=" << dev.scheme.parallelism << std::endl;
                    std::cerr << "ctx.indx=" << ctx.indx << std::endl;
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
#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)

        }
    }
}

#endif // !Y_MKL_Tao_Device_Included
