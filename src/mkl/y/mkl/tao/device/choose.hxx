template <> struct Device:: Choose<Tile1D>
{
    static inline Tile1D & Get(Concurrent::Context &ctx,
                               Device              &dev) noexcept
    {
        return dev.tiles1d[ctx.indx];
    }
};

template <> struct Device:: Choose<Tile2D>
{
    static inline Tile2D & Get(Concurrent::Context &ctx,
                               Device              &dev) noexcept
    {
        return dev.tiles2d[ctx.indx];
    }
};

template <> struct Device:: Choose<UDTile>
{
    static inline UDTile & Get(Concurrent::Context &ctx,
                               Device              &dev) noexcept
    {
        return dev.udtiles[ctx.indx];
    }
};
