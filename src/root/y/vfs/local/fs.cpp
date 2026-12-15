
#include "y/vfs/local/fs.hpp"
#include "y/system/exception.hpp"
#include <cstring>

#if defined(Y_WIN)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#if defined(Y_BSD)
#include <unistd.h>
#include <sys/stat.h>
#endif

namespace Yttrium
{
    const char * const LocalFS::CallSign = "LocalFS";

    LocalFS:: ~LocalFS() noexcept
    {
    }

    LocalFS::LocalFS() noexcept :
    VFS()
    {
    }

#if 0
    void LocalFS:: display(std::ostream &os, size_t indent) const
    {
        initProlog(os,indent)  << callSign();
        initEpilog(os,true);
    }
#endif


    bool LocalFS::tryRemoveFile(const String &path)
    {
        Y_Giant_Lock();
#if defined(Y_BSD)
        if (0 != unlink(path())) return false;
        return true;
#endif

#if defined(Y_WIN)
        if (!::DeleteFile(path())) return false;
        return true;
#endif
		// throw Specific::Exception(CallSign, "TryRemove not implemented");
    }



}

#include "y/container/algorithm/crop.hpp"

namespace Yttrium
{
	// to use FindNextFile API
    String LocalFS:: MakeWin32Path(const String &dirName)
    {
        static const char xtnd[] = { '\\', '*', 0, 0 };

        String res = dirName;
        Algorithm::Trim(res,IsSeparator);
        res.cat(xtnd,3);
        return res;
    }
}


#if defined(Y_BSD)
#include <dirent.h>
#include <cerrno>
#include <sys/stat.h>
#include "y/libc/block/zero.h"

namespace Yttrium
{
    namespace
    {
        class LocalScanner : public VFS::Scanner
        {
        public:
            explicit LocalScanner(VFS &fsys, const String &dirName) :
            VFS::Scanner(fsys,dirName),
            handle(Setup(dirName))
            {
            }

            virtual ~LocalScanner() noexcept
            {
                Y_Giant_Lock();
                assert(0 != handle);
                closedir(handle);
                Coerce(handle) = 0;
            }

            DIR * const handle;

        private:
            Y_Disable_Copy_And_Assign(LocalScanner);

            static inline DIR *Setup(const String &dirName)
            {
                Y_Giant_Lock();
                DIR *d = opendir(dirName());
                if (!d)
                {
                    throw Libc::Exception(errno, "opendir(%s)", dirName());
                }
                return d;
            }

            virtual VFS::Entry *get()
            {
                Y_Giant_Lock();
                assert(0 != handle);
                const dirent * const dp = readdir(handle);
                if (!dp) return 0;
                const String path = dir + dp->d_name;
                return new VFS::Entry(vfs,path);
            }
        };
    }

    VFS::EntryType LocalFS:: findEntryType(const String &path, bool &link) const
    {
        Y_Giant_Lock();
        assert(false==link);

        struct stat buf;
        mode_t &    m = buf.st_mode;

        Y_VZero(buf);
        if(0!=lstat(path.c_str(),&buf))
        {
            return IsUnk;
        }

        if( S_ISLNK(m) )
        {
            //std::cerr << "->link" << std::endl;
            link = true;
            Y_VZero(buf);
            if(0!=stat(path.c_str(),&buf))
            {
                return IsUnk;
            }
        }

        if( S_ISREG(m) )
        {
            return IsReg;
        }

        if( S_ISDIR(m) )
        {
            return IsDir;
        }

        return IsUnk;
    }

    uint64_t  LocalFS:: getFileSize(const String &path) const
    {
        struct stat st;
        memset(&st,0,sizeof(st));
        const char * const fn = path.c_str();
        Y_Giant_Lock();
        if( 0 != stat(fn,&st) )
            throw Libc::Exception(errno,"stat('%s')", fn);
        return st.st_size;
    }


}

#endif // defined(Y_BSD)


#if defined(Y_WIN)
#include "y/pointer/auto.hpp"

namespace Yttrium
{

    class LocalScanner : public VFS::Scanner
    {
    public:
        explicit LocalScanner(VFS &fsys, const String &dirName) :
        VFS::Scanner(fsys,dirName),
        fData(),
        hFind(INVALID_HANDLE_VALUE),
        ready(TRUE)
        {
            Y_Giant_Lock();
			const String wDirName = LocalFS::MakeWin32Path(dirName);
            memset(&fData, 0, sizeof(fData));
            hFind = ::FindFirstFile(wDirName(), &fData);
            if (INVALID_HANDLE_VALUE == hFind)
            {
                throw Windows::Exception(::GetLastError(), "FindFirstFile(%s)", dirName());
            }

        }

        virtual ~LocalScanner() noexcept
        {
			Y_Giant_Lock();
            ::FindClose(hFind);
            hFind = INVALID_HANDLE_VALUE;
            memset(&fData, 0, sizeof(fData));
        }

        WIN32_FIND_DATA fData;
        HANDLE          hFind;
        int             ready;

    private:
        Y_Disable_Copy_And_Assign(LocalScanner);

        virtual VFS::Entry *get()
        {
			Y_Giant_Lock();
            if (ready)
            {
				const char * const cFileName = fData.cFileName;
				const String       cFilePath = dir + cFileName;
                AutoPtr<VFS::Entry> ep = new VFS::Entry(vfs,cFilePath);
                ready = ::FindNextFile(hFind, &fData);
                return ep.yield();
            }
            else
                return 0;
        }
    };

    VFS::EntryType LocalFS:: findEntryType(const String &path, bool &link) const
    {
		Y_Giant_Lock();
		link = false;
		const DWORD res = ::GetFileAttributes(path.c_str());
		if (INVALID_FILE_ATTRIBUTES == res)
		{
			//Win32::Exception excp(::GetLastError(), "GetFileAttr");
			//excp.display();
			return IsUnk;
		}
		//std::cerr << "res=" << res << std::endl;
		
		if ( 0 != (res & FILE_ATTRIBUTE_DIRECTORY) )
			return IsDir;

		if ( 0 != (res & FILE_ATTRIBUTE_ARCHIVE) )
			return IsReg;

        return IsUnk;
    }


    uint64_t LocalFS:: getFileSize(const String &path) const
    {
        
    }

}
#endif // defined(Y_WIN)

namespace Yttrium
{


    VFS::Scanner *LocalFS:: openDirectory(const String &dirName)
    {
        return new LocalScanner(*this, dirName);
    }

}

#if defined(Y_BSD)
#include <sys/types.h>
#endif

namespace Yttrium
{

    void      LocalFS:: makeDirectory(const String &dirName, const bool mayExist)
    {
        Y_Giant_Lock();

#if defined(Y_BSD)
        if( mkdir( dirName.c_str(), S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH) < 0)
        {
            const int err = errno;
            switch(err)
            {
                case EEXIST:
                    if(mayExist) return; // OK
                default:
                    break;
            }
            throw Libc::Exception(err, "mkdir('%s')", dirName.c_str() );
        }
        return;
#endif // defined(Y_BSD)

#if defined(Y_WIN)
        if( ! ::CreateDirectory( dirName.c_str(), 0 ) )
        {
            const DWORD err = ::GetLastError();
            switch(err)
            {
                case ERROR_ALREADY_EXISTS:
                    if(mayExist) return; // OK
                default:
                    break;
            }
            throw Windows::Exception(err,"CreateDirectory('%s')", dirName.c_str() );
        }
        return;
#endif // defined(Y_WIN)

        //throw Specific::Exception("makeDirectory", "Not Implemented");
    }

    bool LocalFS:: tryEraseEmpty(const String &dirName)
    {
        Y_Giant_Lock();

#if defined(Y_BSD)
        if( rmdir( dirName.c_str() ) < 0 ) return false;
        return true;
#endif

#if defined(Y_WIN)
        if( ! ::RemoveDirectory( dirName.c_str()) ) return false;
        return true;
#endif

       // throw Specific::Exception("tryEraseEmpty", "Not Implemented");

    }


    void LocalFS:: moveFile(const String &oldPath, const String &newPath)
    {
        Y_Giant_Lock();
        const char * const src = oldPath.c_str();
        const char * const tgt = newPath.c_str();

#if defined(Y_BSD)
        if( rename(src,tgt) < 0)
            throw Libc::Exception(errno,"rename(%s,%s)",src,tgt);
#endif

#if defined(Y_WIN)
        if( ! ::MoveFile(src,tgt) )
            throw Windows::Exception( ::GetLastError(), "MoveFile(%s,%s)", src, tgt);
#endif

    }

}
