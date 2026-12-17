//! \file

#ifndef Y_MKL_Tao2_Included
#define Y_MKL_Tao2_Included 1

#include "y/mkl/tao/device.hpp"
#include "y/container/matrix.hpp"

namespace Yttrium
{
    namespace MKL
    {

        namespace Tao
        {


            namespace Gist
            {

                //______________________________________________________________
                //
                //
                //
                //! Handle Matrix/Vector common operations
                //
                //
                //______________________________________________________________
                template <
                typename TARGET,
                typename T,
                typename SOURCE,
                typename U>
                struct MulOps
                {
                    //__________________________________________________________
                    //
                    //
                    // Definitions
                    //
                    //__________________________________________________________
                    typedef Cameo::Addition<U> XAdd;    //!< alias

                    //__________________________________________________________
                    //
                    //
                    // Members
                    //
                    //__________________________________________________________
                    TARGET                   * target;  //!< target vector address
                    const Matrix<T>          * matrix;  //!< matrix address
                    SOURCE                   * source;  //!< source vector address


                    //__________________________________________________________
                    //
                    //
                    // Methods
                    //
                    //__________________________________________________________

                    //! perform partial matrix multiplication \param tile vector tile
                    inline void set(Tile1D &tile)
                    {
                        assert(target);
                        assert(matrix);
                        assert(source);

                        XAdd &     xadd = *tile.as<XAdd *>();
                        for(size_t irow=tile.offset,count=tile.length;count>0;--count,++irow)
                            (*target)[irow] = matrix->mul_(irow,xadd,*source);
                    }


                    //! target = matrix*source + rhs \param ctx context to fetch tile1d \param rhs to add
                    template <typename RHS>
                    inline void add(Tile1D &tile, RHS &rhs)
                    {
                        assert(target);
                        assert(matrix);
                        assert(source);

                        XAdd &       xadd  = *tile.as<XAdd *>();
                        for(size_t irow=tile.offset,count=tile.length;count>0;--count,++irow)
                            (*target)[irow] = matrix->muladd_(irow,xadd,*source,rhs);
                    }

                    //! target = matrix*source + rhs \param ctx context to fetch tile1d \param rhs to add
                    template <typename RHS>
                    inline void sub(Tile1D &tile, RHS &rhs)
                    {
                        assert(target);
                        assert(matrix);
                        assert(source);

                        XAdd &       xadd  = *tile.as<XAdd *>();
                        for(size_t irow=tile.offset,count=tile.length;count>0;--count,++irow)
                            (*target)[irow] = matrix->mulsub_(irow,xadd,*source,rhs);
                    }

                };
            }

            //__________________________________________________________________
            //
            //! helper code to prepare tiles for MulOps
            //__________________________________________________________________
#define Y_MKL_TAO2_GIST( CODE )                         \
/**/    assert(target.size() == matrix.rows);           \
/**/    assert(source.size() == matrix.cols);           \
/*      ** get metric                                */ \
/**/    const size_t nr = matrix.rows;                  \
/**/    const size_t nc = matrix.cols;                  \
/*      **  prepare device                           */ \
/**/    device.remap1D(nr).attach(addenda,nc);          \
/*      ** prepare ops                               */ \
/**/    typedef Gist::MulOps<TARGET,T,SOURCE,U> MulOps; \
/**/    MulOps ops =  {                                 \
/**/        &target, &matrix, &source                   \
/**/    };                                              \
/**/    device.invoke1D CODE


            //__________________________________________________________________
            //
            //
            //
            //! Matrix/Vector thru Concurrent::SIMD
            /**
             \param device  handle parallelism
             \param target  target vector
             \param matrix  matrix
             \param source  source vector
             \param addenda collection of Cameo::Addition to populate Device
             */
            //
            //__________________________________________________________________
            template <
            typename TARGET,
            typename T,
            typename SOURCE,
            typename U>
            inline void Mul(Device            & device,
                            TARGET            & target,
                            const Matrix<T>   & matrix,
                            SOURCE            & source,
                            Cameo::Addenda<U> & addenda)
            {
                Y_MKL_TAO2_GIST( (ops, & MulOps::set) );
            }


            //__________________________________________________________________
            //
            //
            //
            //! Matrix/Vector multiplication and addition thru Concurrent::SIMD
            /**
             \param device  handle parallelism
             \param target  target vector
             \param matrix  matrix
             \param source  source vector
             \param rhs     vector to add
             \param addenda collection of Cameo::Addition to populate Device
             */
            //
            //__________________________________________________________________
            template <
            typename TARGET,
            typename T,
            typename SOURCE,
            typename U,
            typename RHS>
            inline void MulAdd(Device            & device,
                               TARGET            & target,
                               const Matrix<T>   & matrix,
                               SOURCE            & source,
                               RHS               & rhs,
                               Cameo::Addenda<U> & addenda)
            {
                Y_MKL_TAO2_GIST(( ops, & MulOps :: template add<RHS>, rhs) );
            }

            //__________________________________________________________________
            //
            //
            //
            //! Matrix/Vector multiplication and subtraction thru Concurrent::SIMD
            /**
             \param device  handle parallelism
             \param target  target vector
             \param matrix  matrix
             \param source  source vector
             \param rhs     vector to sub
             \param addenda collection of Cameo::Addition to populate Device
             */
            //
            //__________________________________________________________________
            template <
            typename TARGET,
            typename T,
            typename SOURCE,
            typename U,
            typename RHS>
            inline void MulSub(Device            & device,
                               TARGET            & target,
                               const Matrix<T>   & matrix,
                               SOURCE            & source,
                               RHS               & rhs,
                               Cameo::Addenda<U> & addenda)
            {
                Y_MKL_TAO2_GIST(( ops, & MulOps :: template sub<RHS>, rhs) );
            }

            

        }

    }
}

#endif // !Y_MKL_Tao2_Included

