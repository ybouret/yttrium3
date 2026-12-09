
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
