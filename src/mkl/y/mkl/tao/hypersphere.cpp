#include "y/mkl/tao/hypersphere.hpp"
#include "y/mkl/tao/norm.hpp"
#include "y/random/gaussian.hpp"
#include "y/type/destroy.hpp"

namespace Yttrium
{

    namespace MKL
    {

        namespace Tao
        {

            template <class T>
            class Hypersphere<T> :: Code : public Object
            {
            public:
                //______________________________________________________________
                //
                //
                // Definitions
                //
                //______________________________________________________________
                typedef Norm<T>  NormType;
                typedef typename NormType::ScalarType ScalarType;
                typedef typename NormType::SAddition  SAddition;

                //______________________________________________________________
                //
                //
                // C++
                //
                //______________________________________________________________
                inline explicit Code(const Random::SharedBits &shbits) :
                gran(shbits),
                sadd()
                {}
                
                inline virtual ~Code() noexcept {}

                //______________________________________________________________
                //
                //
                // Methods
                //
                //______________________________________________________________
                inline void compute(Writable<T> &u)
                {
                    assert(u.size()>0);
                    const size_t dims = u.size();
                    for(size_t i=dims;i>0;--i) u[i] = gran();
                    const ScalarType           den  = NormType::Slow(sadd,u);
                    for(size_t i=dims;i>0;--i) u[i] /= den;
                }


                //______________________________________________________________
                //
                //
                // Members
                //
                //______________________________________________________________
                Random::Gaussian<T> gran; //!< gaussian generator
                SAddition           sadd; //!< scaling for norm

            private:
                Y_Disable_Copy_And_Assign(Code);
            };

#define real_t float
#include "hypersphere.hxx"
#undef real_t

#define real_t double
#include "hypersphere.hxx"
#undef real_t


#define real_t long double
#include "hypersphere.hxx"
#undef real_t


#define real_t XReal<float>
#include "hypersphere.hxx"
#undef real_t

#define real_t XReal<double>
#include "hypersphere.hxx"
#undef real_t


#define real_t XReal<long double>
#include "hypersphere.hxx"
#undef real_t


        }

    }

}


