
#include "y/mkl/tao/orthogonal.hpp"
#include "y/mkl/tao/norm.hpp"
#include "y/exception.hpp"

namespace Yttrium
{

    namespace MKL
    {

        namespace Tao
        {




#define real_t float
#include "orthogonal.hxx"
#undef real_t

#define real_t double
#include "orthogonal.hxx"
#undef real_t


#define real_t long double
#include "orthogonal.hxx"
#undef real_t


#define real_t XReal<float>
#include "orthogonal.hxx"
#undef real_t

#define real_t XReal<double>
#include "orthogonal.hxx"
#undef real_t


#define real_t XReal<long double>
#include "orthogonal.hxx"
#undef real_t

        }
    }
}

