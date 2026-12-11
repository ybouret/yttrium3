#include "y/stream/bz2/output.hpp"
#include "y/libc/file/output.hpp"
#include "y/stream/bz2/error.hpp"
#include "y/ability/lockable.hpp"
#include "y/exception.hpp"

#if defined(_MSC_VER)
#pragma warning ( disable : 4668 )
#endif

#include "y/bzip2/bzlib.h"
#include "y/core/min.hpp"

namespace Yttrium
{
    namespace BZ2
    {

        namespace
        {
            static inline
            BZFILE * BZ2Create(int &        err,
                               FILE * const fp,
                               Y_BZ2_Output_Args_Decl)
            {
                Y_Giant_Lock();
                return BZ2_bzWriteOpen(&err,fp,blockSize100k,0,workFactor);
            }
        }


        class BZ2:: Output:: Code : public Libc::OutputFile
        {
        public:
            static const size_t MaxLength = (size_t) IntegerFor<int>::Maximum;

            template <typename FILENAME>
            inline explicit Code(const FILENAME   & fileName,
                                 const Identifier & title,
                                 Y_BZ2_Output_Args_Decl) :
            Libc::OutputFile(fileName),
            err( BZ_OK ),
            bzf( BZ2Create(err,handle,blockSize100k,workFactor) ),
            uid(title)
            {
                if(BZ_OK!=err)
                    throw Specific:: Exception("BZ2_bzWriteOpen", "'%s': %s", uid->c_str(), Error::Get(err) );
            }


            inline virtual ~Code() noexcept
            {
                Y_Giant_Lock();
                assert(bzf);
                BZ2_bzWriteClose(&err,bzf,0,0,0);
                Coerce(bzf) = 0;
            }

            inline void write(void * const buffer,
                              const size_t length)
            {
                if(length<=MaxLength)
                {
                    writeBlock(buffer,(int)length);
                }
                else
                {
                    char * p = (char *)buffer;
                    size_t n = length; assert(n>0);
                    while(n>0)
                    {
                        const size_t todo = Min(n,MaxLength);
                        writeBlock(p,(int)todo);
                        p += todo;
                        n -= todo;
                    }
                }

            }

            inline void writeBlock(void * const p,
                                   const int    n)
            {
                BZ2_bzWrite(&err,bzf,p,n);
                if(BZ_OK!=err)
                    throw Specific:: Exception("BZ2_bzWrite", "'%s': %s", uid->c_str(), Error::Get(err) );
            }

        private:
            Y_Disable_Copy_And_Assign(Code);
            int              err;
            BZFILE * const   bzf;
            const Identifier uid;



        };

        BZ2:: Output:: Output(const String &fileName,
                              Y_BZ2_Output_Args_Decl) :
        OutputStream(fileName),
        code( new Code(fileName,title,Y_BZ2_Output_Args_Impl) )
        {
        }

        BZ2:: Output:: Output(const char * const fileName,
                              Y_BZ2_Output_Args_Decl) :
        OutputStream(fileName),
        code( new Code(fileName,title,Y_BZ2_Output_Args_Impl) )
        {
        }

        BZ2:: Output:: Output(const StdOut_ &fileName,
                              Y_BZ2_Output_Args_Decl) :
        OutputStream(Y_STDOUT),
        code( new Code(fileName,title,Y_BZ2_Output_Args_Impl) )
        {
        }

        BZ2:: Output:: Output(const StdErr_ &fileName,
                              Y_BZ2_Output_Args_Decl) :
        OutputStream(Y_STDERR),
        code( new Code(fileName,title,Y_BZ2_Output_Args_Impl) )
        {
        }


        BZ2::Output:: ~Output() noexcept
        {
            assert(code);
            Destroy(code);
        }

        void BZ2:: Output:: write(const char C)
        {
            assert(code);
            code->writeBlock((void*)&C,1);
        }

        void BZ2:: Output:: write(const void *const entry, const size_t bytes)
        {
            assert(code);
            code->write( (void*) entry, bytes);
        }

        void BZ2:: Output:: flush()
        {
            assert(code);
            code->flush();
        }

    }

}


