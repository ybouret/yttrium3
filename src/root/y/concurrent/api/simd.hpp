//! \file

#ifndef Y_Concurrent_SIMD_Included
#define Y_Concurrent_SIMD_Included 1

#include "y/concurrent/api/context.hpp"
#include "y/type/va/codec.hpp"
#include "y/type/copy-of.hpp"
#include "y/type/temporary.hpp"
#include "y/container/writable.hpp"
#include "y/object/counted.hpp"
#include "y/ability/identifiable.hpp"

#if defined(_MSC_VER)
#pragma warning ( disable : 4371 ) // layout of class may have changed
#endif

namespace Yttrium
{
    namespace Concurrent
    {

        class Venue;

        //______________________________________________________________________
        //
        //
        //
        //! Single Instruction Multiple Data interface
        //
        //
        //______________________________________________________________________
        class SIMD : public CountedObject, public Writable<Context>, public Identifiable
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            typedef VaEncoder Arguments;                          //!< alias
            typedef void    (*Procedure)(Context &, Arguments &); //!< alias
            typedef void    (*Proc0)(Context &);                  //!< alias


            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
            explicit SIMD() noexcept; //!< setup
            virtual ~SIMD() noexcept; //!< cleanup


            //__________________________________________________________________
            //
            //
            // Interface
            //
            //__________________________________________________________________
            virtual Lockable & sync() noexcept = 0; //!< \return internal synchronisation lock

            //__________________________________________________________________
            //
            //
            // Helper to create dynamic SIMD
            //
            //__________________________________________________________________
            static SIMD * Sequential();             //!< \return new sequential SIMD
            static SIMD * InParallel(const Venue);  //!< \return new parallel SIMD

            //__________________________________________________________________
            //
            //
            // Methods to call functions
            //
            //__________________________________________________________________

            void operator()(Proc0); //!< execute procedure on each context



            //! execute func(ctx,arg1) for each context
            /**
             \param func function
             \param arg1 first argument
             */
            template <typename ARG1> inline
            void operator()( void (*func)(Context &, ARG1 &), ARG1 &arg1 )
            {
                assert(!procedure);
                assert(!arguments);
                assert(func);
                Arguments                    args(func); args << arg1;
                const Temporary<Arguments *> tmpArgs(arguments,&args);
                const Temporary<Procedure>   tmpProc(procedure,Call1<ARG1>);
                run();
            }



            //! execute func(ctx,arg1,arg2) for each context
            /**
             \param func function
             \param arg1 first  argument
             \param arg2 second argument
             */
            template <typename ARG1, typename ARG2> inline
            void operator()(void (*func)(Context &, ARG1 &, ARG2 &), ARG1 &arg1, ARG2 &arg2)
            {
                assert(!procedure);
                assert(!arguments);
                assert(0!=func);
                Arguments                    args(func); args << arg1 << arg2;
                const Temporary<Arguments *> tmpArgs(arguments,&args);
                const Temporary<Procedure>   tmpProc(procedure,Call2<ARG1,ARG2>);
                run();
            }

            //! execute func(ctx,arg1,arg2,arg3) for each context
            /**
             \param func function
             \param arg1 first  argument
             \param arg2 second argument
             \param arg3 third  argument
             */
            template <typename ARG1, typename ARG2, typename ARG3> inline
            void operator()( void (*func)(Context &, ARG1 &, ARG2 &), ARG1 &arg1, ARG2 &arg2, ARG3 &arg3)
            {
                assert(!procedure);
                assert(!arguments);
                assert(func);
                Arguments                    args(func); args << arg1 << arg2 << arg3;
                const Temporary<Arguments *> tmpArgs(arguments,&args);
                const Temporary<Procedure>   tmpProc(procedure,Call3<ARG1,ARG2,ARG3>);
                run();
            }


            //__________________________________________________________________
            //
            //
            // Methods to invoke methods
            //
            //__________________________________________________________________
            
            //! invoke object.method(context) \param object host \param method to invoke
            template <typename OBJECT,typename METHOD> inline
            void operator()(OBJECT &object, METHOD method)
            {
                assert(!procedure);
                assert(!arguments);
                assert(method);
                Arguments                    args(object,method);
                const Temporary<Arguments *> tmpArgs(arguments,&args);
                const Temporary<Procedure>   tmpProc(procedure,Invoke0<OBJECT,METHOD>);
                run();
            }




            //! invoke object.method(context,arg1)
            /**
             \param object host
             \param method to invoke
             \param arg1   first argument
             */
            template <typename OBJECT,typename METHOD, typename ARG1> inline
            void operator()(OBJECT &object, METHOD method, ARG1 &arg1)
            {
                assert(!procedure);
                assert(!arguments);
                assert(method);
                Arguments                    args(object,method); args << arg1;
                const Temporary<Arguments *> tmpArgs(arguments,&args);
                const Temporary<Procedure>   tmpProc(procedure,Invoke1<OBJECT,METHOD,ARG1>);
                run();
            }
            

            //! invoke object.method(context,arg1,arg2)
            /**
             \param object host
             \param method to invoke
             \param arg1   first  argument
             \param arg2   second argument
             */
            template <typename OBJECT,typename METHOD, typename ARG1, typename ARG2> inline
            void operator()(OBJECT &object, METHOD method, ARG1 &arg1, ARG2 &arg2)
            {
                assert(!procedure);
                assert(!arguments);
                assert(method);
                Arguments                    args(object,method); args << arg1 << arg2;
                const Temporary<Arguments *> tmpArgs(arguments,&args);
                const Temporary<Procedure>   tmpProc(procedure,Invoke2<OBJECT,METHOD,ARG1,ARG2>);
                run();
            }


        protected:
            virtual void run() = 0; //!< run procedure on each context with optional argument(s)
            Procedure  procedure;   //!< temporary procedure
            Arguments *arguments;   //!< temporary arguments



        private:
            Y_Disable_Copy_And_Assign(SIMD); //!< discarded

#if !defined(DOXYGEN_SHOULD_SKIP_THIS)
            static void Call0(Context &ctx, Arguments &args);

            template <typename ARG1> static
            void Call1(Context &ctx, Arguments &args)
            {
                typedef void (*LocalFunc)(Context &, ARG1 &);
                VaDecoder        ap(args);
                LocalFunc const  func = ap.pull<LocalFunc>();
                ARG1           & arg1 = ap.as<ARG1>();
                func(ctx,arg1);
            }

            template <typename ARG1, typename ARG2> static
            void Call2(Context &ctx, Arguments &args)
            {
                typedef void (*LocalFunc)(Context &, ARG1 &, ARG2 &);
                VaDecoder       ap(args);
                LocalFunc const func = ap.pull<LocalFunc>();
                ARG1 &          arg1 = ap.as<ARG1>();
                ARG2 &          arg2 = ap.as<ARG2>();
                func(ctx,arg1,arg2);
            }

            template <typename ARG1, typename ARG2, typename ARG3> static
            void Call3(Context &ctx, Arguments &args)
            {
                typedef void (*LocalFunc)(Context &, ARG1 &, ARG2 &, ARG3 &);
                VaDecoder       ap(args);
                LocalFunc const func = ap.pull<LocalFunc>();
                ARG1 &          arg1 = ap.as<ARG1>();
                ARG2 &          arg2 = ap.as<ARG2>();
                ARG3 &          arg3 = ap.as<ARG3>();
                func(ctx,arg1,arg2,arg3);
            }


            template <typename OBJECT, typename METHOD> static inline
            void Invoke0(Context &ctx, Arguments &args)
            {
                VaDecoder  ap(args);
                OBJECT   & host = ap.as<OBJECT>();
                METHOD     meth = ap.pull<METHOD>();
                (host.*meth)(ctx);
            }

            template <typename OBJECT, typename METHOD, typename ARG1> static inline
            void Invoke1(Context &ctx, Arguments &args)
            {
                VaDecoder ap(args);
                OBJECT  & host = ap.as<OBJECT>();
                METHOD    meth = ap.pull<METHOD>();
                (host.*meth)(ctx,ap.as<ARG1>());
            }

            template <typename OBJECT, typename METHOD, typename ARG1, typename ARG2> static inline
            void Invoke2(Context &ctx, Arguments &args)
            {
                VaDecoder ap(args);
                OBJECT &  host = ap.as<OBJECT>();
                METHOD    meth = ap.pull<METHOD>();
                ARG1    & arg1 = ap.as<ARG1>();
                ARG2    & arg2 = ap.as<ARG2>();
                (host.*meth)(ctx, arg1, arg2);
            }

            


#endif // !defined(DOXYGEN_SHOULD_SKIP_THIS)

        };


    }




}

#endif // !Y_Concurrent_SIMD_Included
