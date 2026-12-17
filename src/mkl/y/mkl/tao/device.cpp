
#include "y/mkl/tao/device.hpp"
#include "y/type/destroy.hpp"

namespace Yttrium
{
    namespace MKL
    {

        namespace Tao
        {




            Device:: ~Device() noexcept
            {

            }

            Device:: Device(const Concurrent::Engine &engine) :
            Concurrent::Engine(engine),
            scheme(simd->size()),
            tiles1d(scheme,simd->sync()),
            tiles2d(scheme,simd->sync()),
            udtiles(scheme,simd->sync())
            {
            }
            

            Tiles1D & Device:: remap1D(const size_t n) noexcept
            {
                tiles1d.remap(1,n, simd->sync());
                return tiles1d;
            }

            Tiles2D & Device:: remap2D(const MatrixMetrics &metrics) noexcept
            {
                static const Tile2D::vertex_t org(1,1);
                const Tile2D::vertex_t        vtx(metrics.cols,metrics.rows);
                tiles2d.remap(org,vtx, simd->sync());
                return tiles2d;
            }

            UDTiles &  Device:: remapUD(const size_t n) noexcept
            {
                udtiles.remap(n,simd->sync());
                return udtiles;
            }



        }


    }
}
