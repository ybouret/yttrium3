
//! \file

#ifndef Y_MKL_Fit_LeastSquaresCore_Included
#define Y_MKL_Fit_LeastSquaresCore_Included 1


#include "y/mkl/fit/sample/probe.hpp"
#include "y/mkl/numeric.hpp"
#include "y/field/1d.hpp"
#include "y/xml/element.hpp"
#include "y/type/temporary.hpp"

namespace Yttrium
{
    namespace MKL
    {
        namespace Fit
        {

            //__________________________________________________________________
            //
            //
            //! Curvature computation result
            //
            //__________________________________________________________________
            enum CurvatureResult
            {
                Straight, //!< used required lambda
                Expanded, //!< needed expansion
                Singular  //!< too much expansion
            };

            //__________________________________________________________________
            //
            //
            //! Curvature name
            //
            //__________________________________________________________________
            struct CurvatureNamed
            {
                //! \return named value
                static const char * Value(const CurvatureResult) noexcept;
            };

            //__________________________________________________________________
            //
            //
            //
            //! ABSCISSA only part of LeastSquares
            //
            //
            //__________________________________________________________________
            template <typename ABSCISSA>
            class LeastSquaresCore : public Probe<ABSCISSA>
            {
            public:
                //______________________________________________________________
                //
                //
                // Definitions
                //
                //______________________________________________________________
                static const unit_t PMIN; //!< minimum approximation lambda[PMIN] = 0
                static const unit_t PMAX; //!< maximum approximation
                typedef Field::In1D<ABSCISSA>              Lambda;         //!< alias
                typedef Probe<ABSCISSA>                    ProbeType;      //!< alias
                typedef typename ProbeType::AdditionHandle AdditionHandle; //!< alias
                typedef typename ProbeType::AdditionType   AdditionType;   //!< alias

                using ProbeType::sumBeta;
                using ProbeType::sumAlpha;

                class Code;

                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________
                explicit LeastSquaresCore();          //!< setup
                virtual ~LeastSquaresCore() noexcept; //!< cleanup

                //______________________________________________________________
                //
                //
                // Interface
                //
                //______________________________________________________________

                //! for optimizer \return intermediate value in aini:aend
                virtual ABSCISSA operator()(const ABSCISSA) = 0;


                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________
                static void Decrease(unit_t &p) noexcept; //!< p = Max(PMIN,--p)
                static bool Increase(unit_t &p) noexcept; //!< ++p, error iff p>PMAX

                //______________________________________________________________
                //
                //
                // Members
                //
                //______________________________________________________________
            private:
                Code * const             code;      //!< inner code

            public:
                Vector<ABSCISSA>         beta;      //!< descent direction
                Matrix<ABSCISSA>         alpha;     //!< approximate hessian
                Matrix<ABSCISSA>         curv;      //!< approximate curvature
                Vector<ABSCISSA>         step;      //!< approximate step
                Vector<ABSCISSA>         aini;      //!< ini point
                Vector<ABSCISSA>         aend;      //!< end point
                Vector<ABSCISSA>         atmp;      //!< tmp point
                const Lambda             lambda;    //!< inner lambda values
                const ABSCISSA           zero;      //!< 0
                const ABSCISSA           one;       //!< 1

            private:
                Y_Disable_Copy_And_Assign(LeastSquaresCore); //!< discarded

            protected:

                void buildLambda() noexcept; //!< setup lamnda

                //! prepare core memory \param nvar number of variables
                void prepareCoreFor(const size_t nvar);


                //! compile beta and alpha from sumBeta and sumAlpha
                /**
                 \param vars variables
                 \param used flags
                 */
                void compileFrom(const Variables      &vars,
                                 const Readable<bool> &used);


                //! compile curvature from alpha and lambda[p]
                /**
                 \param  p approximation
                 \return Straight: ok, Expanded: p was increased, Singular: singular point
                 */
                CurvatureResult buildCurvature(unit_t &p);

                //! build covariance in curv from alpha \return true iff not singular
                bool buildCovariance();


                //! compute step from curvature and beta
                void computeStep();

                //! \return true iff all parameters are converged
                bool     converged(XML::Log &) const;

                //! optimize decreasing step, D2_end < D2_ini
                /**
                 \param xml output
                 \param D2_ini D2 at aini
                 \param D2_end D2 at aend
                 \return optimized D2, aend is updated
                 */
                ABSCISSA optimized(XML::Log &     xml,
                                   const ABSCISSA D2_ini,
                                   const ABSCISSA D2_end);


                //! \param u in[0:1] \return aini*(1-u)+aend*u
                const Readable<ABSCISSA> & makeTemp(const ABSCISSA u) noexcept;

                //! compute Errors one D2 and alpha are evaluated
                void computeErrors(XML::Log             & xml,
                                   Writable<ABSCISSA>   & aerr,
                                   const Readable<bool> & used,
                                   const Variables      & vars,
                                   const ABSCISSA         D2,
                                   const size_t           card);

            };

            //! definition
            template <typename ABSCISSA>
            const unit_t LeastSquaresCore<ABSCISSA>::PMIN = - (int)( Numeric<ABSCISSA>::DIG + 1);

            //! defintion
            template <typename ABSCISSA>
            const unit_t LeastSquaresCore<ABSCISSA>::PMAX = Numeric<ABSCISSA>::MAX_10_EXP;


        }
    }
}

#endif // !Y_MKL_Fit_LeastSquaresCore_Included

