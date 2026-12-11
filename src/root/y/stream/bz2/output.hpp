//! \file

#ifndef Y_BZ2_Output_Included
#define Y_BZ2_Output_Included 1

#include "y/stream/output.hpp"
#include "y/libc/stderr.hpp"
#include "y/libc/stdout.hpp"

namespace Yttrium
{
    namespace BZ2
    {

        //! helper to declare compression args
#define Y_BZ2_Output_Args_Decl int blockSize100k, int workFactor

        //! helper to implement compression args
#define Y_BZ2_Output_Args_Impl blockSize100k,workFactor

        //______________________________________________________________________
        //
        //
        //
        //! Output bzFile
        //
        //
        //______________________________________________________________________
        class Output : public OutputStream
        {
        public:
            //__________________________________________________________________
            //
            //
            // Declarations
            //
            //__________________________________________________________________
            static const int minBlockSize100k = 1;   //!< alias
            static const int maxBlockSize100k = 9;   //!< alias
            static const int minWorkFactor    = 0;   //!< alias
            static const int maxWorkFactor    = 250; //!< alias
            class Code;

            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________

            //! setup
            explicit Output(const String &,     Y_BZ2_Output_Args_Decl); //!< open file
            explicit Output(const char * const, Y_BZ2_Output_Args_Decl); //!< open file
            explicit Output(const StdOut_ &,    Y_BZ2_Output_Args_Decl); //!< open stdout
            explicit Output(const StdErr_ &,    Y_BZ2_Output_Args_Decl); //!< open stderr

            //! cleanup
            virtual ~Output() noexcept;

            //__________________________________________________________________
            //
            //
            // Interface
            //
            //__________________________________________________________________

            virtual void write(const char);
            virtual void write(const void * const, const size_t);
            virtual void flush();


        private:
            Y_Disable_Copy_And_Assign(Output); //!< discarded
            Code * const code;                 //!< inner code
        };
    }
}


#endif // !Y_BZ2_Output_Included
