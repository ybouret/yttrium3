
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

//! host.method(tile)
template <typename TILE,typename OBJECT, typename METHOD>
inline void invoke(OBJECT &host, METHOD &meth)
{
    typedef Invoke0<TILE,OBJECT,METHOD> Wrap;
    Device           &   self = *this;
    Concurrent::SIMD &   core = **this;
    Wrap                 wrap = { &self, &host, meth };
    core(wrap, & Wrap::call);
}

template <typename TILE,typename OBJECT,typename METHOD, typename ARG1>
struct Invoke1
{
    Device * dev;
    OBJECT * host;
    METHOD   meth;
    ARG1   * arg1;

    inline void call(Concurrent::Context &ctx)
    {
        assert(dev); assert(host); assert(meth); assert(arg1);
        TILE   & tile = Choose<TILE>::Get(ctx,*dev);
        OBJECT & obj_ = *host;
        ARG1   & a1__ = *arg1;
        (obj_.*meth)(tile,a1__);
    }
};

//! host.method(tile,arg1)
template <typename TILE,typename OBJECT, typename METHOD, typename ARG1>
inline void invoke(OBJECT &host, METHOD &meth, ARG1 &arg1)
{
    typedef Invoke1<TILE,OBJECT,METHOD,ARG1> Wrap;
    Device           &   self = *this;
    Concurrent::SIMD &   core = **this;
    Wrap                 wrap = { &self, &host, meth, &arg1};
    core(wrap, & Wrap::call);
}

template <typename TILE,typename OBJECT,typename METHOD, typename ARG1, typename ARG2>
struct Invoke2
{
    Device * dev;
    OBJECT * host;
    METHOD   meth;
    ARG1   * arg1;
    ARG2   * arg2;

    inline void call(Concurrent::Context &ctx)
    {
        assert(dev); assert(host); assert(meth); assert(arg1); assert(arg2);
        TILE   & tile = Choose<TILE>::Get(ctx,*dev);
        OBJECT & obj_ = *host;
        ARG1   & a1__ = *arg1;
        ARG2   & a2__ = *arg2;
        (obj_.*meth)(tile,a1__,a2__);
    }
};

//! host.method(tile,arg1,arg2)
template <typename TILE,typename OBJECT, typename METHOD, typename ARG1, typename ARG2>
inline void invoke(OBJECT &host, METHOD &meth, ARG1 &arg1, ARG2 &arg2)
{
    typedef Invoke2<TILE,OBJECT,METHOD,ARG1,ARG2> Wrap;
    Device           &   self = *this;
    Concurrent::SIMD &   core = **this;
    Wrap                 wrap = { &self, &host, meth, &arg1, &arg2};
    core(wrap, & Wrap::call);
}
