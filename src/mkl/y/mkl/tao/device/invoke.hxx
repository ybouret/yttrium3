
template <typename TILE,typename OBJECT,typename METHOD>
struct Invoke0
{
    Device * dev;
    OBJECT * host;
    METHOD   meth;
    
    inline void call(Concurrent::Context &ctx)
    {
        assert(dev); assert(host); assert(meth);
        TILE   & tile = Choose<TILE>::Get(ctx,*dev);
        OBJECT & obj_ = *host;
        (obj_.*meth)(tile);
    }
};
