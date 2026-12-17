
#include "y/mkl/tao/2.hpp"
#include "y/utest/run.hpp"

#include "y/container/cxx/array.hpp"
#include "y/core/rand.hpp"
#include "y/random/type-gen.hpp"

#include "y/mkl/tao/norm.hpp"

using namespace Yttrium;
using namespace MKL;

Y_UTEST(tao2)
{
    Concurrent::Engine seqEngine = Concurrent::SIMD::Sequential();
    Concurrent::Engine parEngine = Concurrent::SIMD::InParallel(0);

    MKL::Tao::Device seq(seqEngine);
    MKL::Tao::Device par(parEngine);
    Core::Rand       ran;

    const size_t nr = 4;
    const size_t nc = 3;
    Matrix<double>         A(nr,nc);
    CxxArray<double>       lhs(nr);
    CxxArray<double>       lhsSeq(nr);
    CxxArray<double>       lhsPar(nr);
    CxxArray<double>       rhs(nc);
    Cameo::Addenda<double> addenda;

    Random::Generate::Array(ran,rhs);
    Random::Generate::Matrix(ran,A);

    std::cerr << "A=" << A << std::endl;
    std::cerr << "rhs=" << rhs << std::endl;
    std::cerr << std::endl;

    lhs.ld(0); A.mul(lhs,rhs);
    std::cerr << "lhs   =" << lhs << std::endl;

    lhsSeq.ld(0); Tao::Mul(seq,lhsSeq,A,rhs,addenda); std::cerr << "lhsSeq=" << lhsSeq << std::endl;
    lhsPar.ld(0); Tao::Mul(par,lhsPar,A,rhs,addenda); std::cerr << "lhsPar=" << lhsPar << std::endl;

    const double d2Seq = Tao::Norm<double>::L2(*addenda.make(1),lhs,lhsSeq);
    const double d2Par = Tao::Norm<double>::L2(*addenda.make(1),lhs,lhsPar);
    Y_PRINTV(d2Seq);
    Y_PRINTV(d2Par);


}
Y_UDONE()

