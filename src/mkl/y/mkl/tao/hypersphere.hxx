
template <> Hypersphere<real_t> :: Hypersphere(const Random::SharedBits &sharedBits) :
code( new Code(sharedBits) )
{
}


template <> Hypersphere<real_t>:: ~Hypersphere() noexcept
{
    assert(code);
    Destroy(code);
}

template <>
void Hypersphere<real_t>:: operator()(Writable<real_t> &u)
{
    assert(code);
    code->compute(u);
}
