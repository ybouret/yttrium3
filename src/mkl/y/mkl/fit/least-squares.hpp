//! \file

#ifndef Y_MKL_Fit_LeastSquares_Included
#define Y_MKL_Fit_LeastSquares_Included 1


#include "y/mkl/fit/least-squares/core.hpp"
#include "y/mkl/fit/sample.hpp"
#include "y/stream/libc/output.hpp"

namespace Yttrium
{
    namespace MKL
    {
        namespace Fit
        {

            struct Strategy
            {
                static const unsigned TriggerBacktrack = 0x01; //!< further optimization upon successful step
                static const unsigned ForbidSignChange = 0x02; //!< keep same signs for parameters
            };

            //__________________________________________________________________
            //
            //
            //
            //! LeastSquares interface
            //
            //
            //__________________________________________________________________
            template <typename ABSCISSA, typename ORDINATE>
            class LeastSquares : public LeastSquaresCore<ABSCISSA>
            {
            public:
                //______________________________________________________________
                //
                //
                // Definitions
                //
                //______________________________________________________________
                typedef LeastSquaresCore<ABSCISSA>          CoreType;       //!< alias
                typedef typename CoreType::AddendaType      AddendaType;    //!< alias
                typedef Sample<ABSCISSA,ORDINATE>           SampleType;     //!< alias
                typedef typename SampleType::FunctionType   FunctionType;   //!< alias
                typedef typename SampleType::GradientType   GradientType;   //!< alias
                typedef typename SampleType::AdditionType   AdditionType;   //!< alias
                typedef typename SampleType::AdditionHandle AdditionHandle; //!< alias

                using CoreType:: beta;
                using CoreType:: curv;
                using CoreType:: step;
                using CoreType:: aini;
                using CoreType:: aend;
                using CoreType:: atmp;

                using CoreType:: one;
                using CoreType:: zero;

                using CoreType:: sumD2;
                using CoreType:: sumBeta;
                using CoreType:: sumAlpha;

                using CoreType:: converged;

                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________
                inline explicit LeastSquares()  :
                CoreType(),
                dFda(),
                myF(0),
                myS(0)
                {

                }

                inline virtual ~LeastSquares() noexcept
                {

                }

                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________

                //! compute D2
                /**
                 \param S sample
                 \param F function
                 \param a parameters
                 \return current D2
                 */
                inline ABSCISSA D2(SampleType               &S,
                                   FunctionType             &F,
                                   const Readable<ABSCISSA> &a)
                {
                    sumD2.ldz();
                    return S.D2(*this,F,a);
                }

                //! compute D2 and differential metrics
                /**
                 \param S    sample
                 \param G    gradient
                 \param aorg parameters
                 \param used flags
                 \return current D2
                 */
                inline ABSCISSA D2full(SampleType               &S,
                                       GradientType             &G,
                                       const Readable<ABSCISSA> &aorg,
                                       const Readable<bool>     &used)
                {
                    //----------------------------------------------------------
                    // prepare resources
                    //----------------------------------------------------------
                    prepareFor(S);

                    //----------------------------------------------------------
                    // gather components
                    //----------------------------------------------------------
                    const ABSCISSA result =  S.D2(*this,G,aorg,used,dFda);

                    //----------------------------------------------------------
                    // compile components
                    //----------------------------------------------------------
                    this->compileFrom(S.vars,used);

                    //----------------------------------------------------------
                    // return D2
                    //----------------------------------------------------------
                    return result;
                }

#include "y/mkl/fit/least-squares/loop.hxx"
#include "y/mkl/fit/least-squares/error.hxx"

                //______________________________________________________________
                //
                //
                // Members
                //
                //______________________________________________________________
                Vector<ORDINATE> dFda; //!< local gradient


            private:
                Y_Disable_Copy_And_Assign(LeastSquares); //!< discarded
                FunctionType * myF;                      //!< alias to current function
                SampleType   * myS;                      //!< alias to current sample

                //! prepare all memory \param S source sample
                inline void prepareFor(const SampleType &S)
                {
                    const size_t nvar = S.vars.span;
                    this->prepareCoreFor(nvar);
                    dFda.adjust(nvar);
                }

                
                inline virtual ABSCISSA operator()(const ABSCISSA u)
                {
                    assert(myF);
                    assert(myS);
                    FunctionType  & F = *myF;
                    SampleType    & S = *myS;
                    return D2(S,F,this->makeTemp(u));
                }
            };

        }

    }
}



#endif // !Y_MKL_Fit_LeastSquares_Included
