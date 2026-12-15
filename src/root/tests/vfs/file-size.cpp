#include "y/vfs/local/fs.hpp"
#include "y/utest/run.hpp"
#include "y/pointer/auto.hpp"


using namespace Yttrium;

Y_UTEST(vfs_file_size)
{
    VFS                  & fs = LocalFS:: Instance();
    const String           dir = argc > 1 ? argv[1] : ".";
    AutoPtr<VFS::Scanner>  scan = fs.openDirectory(dir);
    AutoPtr<VFS::Entry>    ep;

    while( (ep=scan->get()).isValid() )
    {
        if(ep->isReg())
        {
            std::cerr << ep << " #" << fs.getFileSize(ep->path) << std::endl;

        }
    }

}
Y_UDONE()
