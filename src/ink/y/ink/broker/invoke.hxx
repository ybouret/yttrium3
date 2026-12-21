template <typename PIXMAP, typename OBJECT, typename METHOD>
struct Invoke0
{
    PIXMAP *pxm;
    OBJECT *host;
    METHOD  meth;
};

template <typename PIXMAP, typename OBJECT, typename METHOD> inline
void invoke_(Context &ctx, Invoke0<PIXMAP,OBJECT,METHOD> &arg)
{
    assert(arg.pxm);
    assert(arg.host);
    assert(arg.meth);
    Tile   & tile = (*this)[ctx.indx];
    OBJECT & host = *arg.host;
    METHOD   meth = arg.meth;
    (host.*meth)(tile,*arg.pxm);
}

template <typename PIXMAP, typename OBJECT, typename METHOD, typename SOURCE>
struct Invoke1
{
    PIXMAP * pxm;
    OBJECT * host;
    METHOD   meth;
    SOURCE * src;
};

template <typename PIXMAP, typename OBJECT, typename METHOD, typename SOURCE> inline
void invoke_(Context &ctx, Invoke1<PIXMAP,OBJECT,METHOD,SOURCE> &arg)
{
    assert(arg.pxm);
    assert(arg.host);
    assert(arg.meth);
    assert(arg.src);

    Tile   & tile = (*this)[ctx.indx];
    OBJECT & host = *arg.host;
    METHOD   meth =  arg.meth;
    (host.*meth)(tile,*arg.pxm,*arg.src);
}

template <typename PIXMAP, typename OBJECT, typename METHOD, typename SOURCE, typename EXTRA1>
struct Invoke2
{
    PIXMAP * pxm;
    OBJECT * host;
    METHOD   meth;
    SOURCE * src;
    EXTRA1 * ex1;
};

template <typename PIXMAP, typename OBJECT, typename METHOD, typename SOURCE,typename EXTRA1> inline
void invoke_(Context &ctx, Invoke2<PIXMAP,OBJECT,METHOD,SOURCE,EXTRA1> &arg)
{
    assert(arg.pxm);
    assert(arg.host);
    assert(arg.meth);
    assert(arg.src);
    assert(arg.ex1);

    Tile   & tile = (*this)[ctx.indx];
    OBJECT & host = *arg.host;
    METHOD   meth =  arg.meth;
    (host.*meth)(tile,*arg.pxm,*arg.src,*arg.ex1);
}

