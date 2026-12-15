#include "y/vfs/local/fs.hpp"
#include "y/utest/run.hpp"
#include "y/pointer/auto.hpp"

#if defined(Y_WIN)

#include <windows.h>

namespace Yttrium
{
	namespace Windows
	{
		class ReadOnlyFileHandle
		{
		public:

			ReadOnlyFileHandle(const String& path);
			~ReadOnlyFileHandle() noexcept;

			uint64_t getSize() const;

			HANDLE handle;

		private:
			Y_Disable_Copy_And_Assign(ReadOnlyFileHandle);
		};
	}
}

#include "y/system/exception.hpp"

namespace Yttrium
{
	namespace Windows
	{
		static HANDLE openExistingFile(const char* const path)
		{
			assert(0 != path);
			Y_Giant_Lock();
			HANDLE h = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
			if (INVALID_HANDLE_VALUE == h)
				throw Windows::Exception(GetLastError(), "open('%s')", path);
			return h;
		}

		ReadOnlyFileHandle::ReadOnlyFileHandle(const String& path) :
			handle(openExistingFile(path.c_str()))
		{

		}

		ReadOnlyFileHandle:: ~ReadOnlyFileHandle() noexcept
		{
			assert(INVALID_HANDLE_VALUE != handle);
			(void)CloseHandle(handle);
		}

		uint64_t ReadOnlyFileHandle::getSize() const
		{
			LARGE_INTEGER res;
			Y_Giant_Lock();
			if (!GetFileSizeEx(handle, &res))
				throw Windows::Exception(GetLastError(), "GetFileSizeEx");

			return (uint64_t)res.QuadPart;
		}
	}

}

#include "y/stream/libc/output.hpp"
#endif

using namespace Yttrium;

Y_UTEST(vfs_file_size)
{
#if defined(Y_WIN)
	const String  fn    = "rofile.txt";
	const String  data = "Hello, World!\n";
	{
		OutputFile fp(fn);
		fp << data;
	}

	{
		Windows::ReadOnlyFileHandle ro(fn);
		Y_CHECK(data.size() == ro.getSize());
	}
#endif

	VFS& fs = LocalFS::Instance();
	const String           dir = argc > 1 ? argv[1] : ".";
	AutoPtr<VFS::Scanner>  scan = fs.openDirectory(dir);
	AutoPtr<VFS::Entry>    ep;

	while ((ep = scan->get()).isValid())
	{
		if (ep->isReg())
		{
			std::cerr << ep << " #" << fs.getFileSize(ep->path) << std::endl;

		}
	}

}
Y_UDONE()
