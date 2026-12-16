#include "y/mkl/tao/device.hpp"
#include "y/utest/run.hpp"

#include "y/container/cxx/array.hpp"

using namespace Yttrium;
using namespace MKL;

namespace
{

    static inline
    void Proc1(Tao::Tile1D &tile, CxxArray<size_t> &data)
    {
        //data[tile.indx] = tile.indx;
        Y_Lock(tile.sync);
        std::cerr << tile << "/Proc1" << std::endl;
    }

    static inline
    void Proc2(Tao::Tile2D &tile, CxxArray<size_t> &data)
    {
        data[tile.indx] = tile.indx;
        Y_Lock(tile.sync);
        std::cerr << tile << "/Proc2" << std::endl;
    }


    static inline
    void ProcU(Tao::UDT &tile, CxxArray<size_t> &data)
    {
        data[tile.indx] = tile.indx;
        Y_Lock(tile.sync);
        std::cerr << tile << "/ProcU" << std::endl;
    }

    template <typename TILE>
    static inline
    void ProcWith2(TILE &tile, CxxArray<size_t> &data, size_t &offset)
    {
        data[tile.indx] = tile.indx+offset;
        Y_Lock(tile.sync);
        std::cerr << tile << "/ProcWith2" << std::endl;
    }

    template <typename TILE>
    static inline
    void ProcWith3(TILE &tile, CxxArray<size_t> &data, size_t &offset, int &info)
    {
        data[tile.indx] = tile.indx+offset;
        Y_Lock(tile.sync);
        std::cerr << tile << "/ProcWith3(info=" << info << ")" << std::endl;
    }



}

Y_UTEST(tao_device)
{
    Concurrent::Engine seqEngine = Concurrent::SIMD::Sequential();
    Concurrent::Engine parEngine = Concurrent::SIMD::InParallel(0);

    Tao::Device seq(seqEngine);
    Tao::Device par(parEngine);

    
    Y_SIZEOF(Tao::Device);

    Cameo::Addenda<double> addenda;
    par.tiles1d.attach(addenda);
    // same than    par.tiles2d.link(addenda->head);
    // or same than par.udts.link(addenda->head);


    std::cerr << "Nodes:" << std::endl;
    for(const Cameo::Addition<double> *a = addenda->head; a; a=a->next)
    {
        std::cerr << "\tnode @" << (void*)a << std::endl;
    }
    std::cerr << std::endl;

    std::cerr << "in 1D:" << std::endl;
    par.tiles1d.displayContent(std::cerr,4);

    std::cerr << "in 2D:" << std::endl;
    par.tiles2d.displayContent(std::cerr,4);
    std::cerr << std::endl;

    std::cerr << "in UDT::" << std::endl;
    par.udts.displayContent(std::cerr,4);
    std::cerr << std::endl;

    std::cerr << "remap 1D:" << std::endl;
    par.remapT1D(10);
    par.tiles1d.displayContent(std::cerr,4);

    std::cerr << "remap 2D:" << std::endl;
    par.remapT2D( MatrixMetrics(5,8) );
    par.tiles2d.displayContent(std::cerr,4);

    std::cerr << "remap UDT:" << std::endl;
    par.remapUDT( 6 );
    par.udts.displayContent(std::cerr,4);
    std::cerr << std::endl;

    Y_PRINTV(par.scheme.parallelism);
    Y_PRINTV(parEngine->size());
    

    CxxArray<size_t> data(par->size());

    std::cerr << "in1D" << std::endl;
    data.ld(0);
    std::cerr << "\tdata=" << data << std::endl;
    par(Proc1,data);
    std::cerr << "\tdata=" << data << std::endl;
    std::cerr << std::endl;
    return 0;


    std::cerr << "in2D" << std::endl;
    data.ld(0);
    std::cerr << "\tdata=" << data << std::endl;
    par(Proc2,data);
    std::cerr << "\tdata=" << data << std::endl;
    std::cerr << std::endl;

    std::cerr << "UDTS" << std::endl;
    data.ld(0);
    std::cerr << "\tdata=" << data << std::endl;
    par(ProcU,data);
    std::cerr << "\tdata=" << data << std::endl;
    std::cerr << std::endl;

    size_t offset = 1;
    par(ProcWith2<Tao::Tile1D>,data,offset);
    par(ProcWith2<Tao::Tile2D>,data,offset);
    par(ProcWith2<Tao::UDT>,   data,offset);
    std::cerr << std::endl;

    int    info = 7;
    par(ProcWith3<Tao::Tile1D>,data,offset,info);
    par(ProcWith3<Tao::Tile2D>,data,offset,info);
    par(ProcWith3<Tao::UDT>,   data,offset,info);

}
Y_UDONE()

