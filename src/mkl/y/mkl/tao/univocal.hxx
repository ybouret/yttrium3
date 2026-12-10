
template <>
Univocal<real_t>:: Univocal() :
code( new Code() )
{
}

template <>
Univocal<real_t>:: ~Univocal() noexcept
{
    assert(code);
    Destroy(code);
}


template <>
bool Univocal<real_t>:: operator()( Writable<real_t> &v )
{
    assert(code);
    return code->make(v);
}

template <>
typename Univocal<real_t>::ScalarType Univocal<real_t>:: L2(const Readable<real_t> &v)
{
    assert(code);
    return Norm<real_t>::L2(code->sadd,v);
}



template <>
typename Univocal<real_t>::ScalarType Univocal<real_t>:: Ls(const Readable<real_t> &v)
{
    assert(code);
    return Norm<real_t>::Slow(code->sadd,v);
}

template <>
typename Univocal<real_t>::ScalarType Univocal<real_t>:: Lf(const Readable<real_t> &v)
{
    assert(code);
    return Norm<real_t>::Fast(code->sadd,v);
}

