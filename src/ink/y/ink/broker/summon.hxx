
template <typename PIXMAP, typename FUNCTION>
struct Summon0
{
    PIXMAP   *pxm;
    FUNCTION *func;

};

template <typename PIXMAP, typename FUNCTION> inline
void summonFunction(Context &ctx, Summon0<PIXMAP,FUNCTION> &arg)
{
    assert(arg.pxm);
    assert(arg.func);
    Tile   & tile = (*this)[ctx.indx];
    PIXMAP & pxm  = *arg.pxm;
    (*arg.func)(tile,pxm);
}


template <typename PIXMAP, typename FUNCTION, typename ARG1>
struct Summon1
{
    PIXMAP   *pxm;
    FUNCTION *func;
    ARG1     *arg1;
};

template <typename PIXMAP, typename FUNCTION, typename ARG1> inline
void summonFunction(Context &ctx, Summon1<PIXMAP,FUNCTION,ARG1> &arg)
{
    assert(arg.pxm);
    assert(arg.func);
    assert(arg.arg1);
    Tile   & tile = (*this)[ctx.indx];
    PIXMAP & pxm  = *arg.pxm;
    ARG1   & arg1 = *arg.arg1;
    (*arg.func)(tile,pxm,arg1);
}

template <typename PIXMAP, typename FUNCTION, typename EXTRA1, typename EXTRA2>
struct Summon2 {
    PIXMAP   *pxm;
    FUNCTION *fcn;
    EXTRA1   *xt1;
    EXTRA2   *xt2;
};


template <typename PIXMAP, typename FUNCTION, typename EXTRA1, typename EXTRA2> inline
void summonFunction(Context &ctx, Summon2<PIXMAP,FUNCTION,EXTRA1,EXTRA2> &arg)
{
    assert(arg.pxm);
    assert(arg.fcn);
    assert(arg.xt1);
    assert(arg.xt2);
    Tile     & tile = (*this)[ctx.indx];
    PIXMAP   & pxm  = *arg.pxm;
    EXTRA1   & xt1 = *arg.xt1;
    EXTRA2   & xt2 = *arg.xt2;
    (*arg.fcn)(tile,pxm,xt1,xt2);
}
