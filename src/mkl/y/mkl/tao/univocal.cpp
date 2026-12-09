#include "y/mkl/tao/univocal.hpp"
#include "y/mkl/tao/norm.hpp"

namespace Yttrium
{

    namespace MKL
    {

        namespace Tao
        {

            template <typename T>
            class Univocal<T> :: Code : public Object
            {
            public:
                typedef Norm<T>  NormType;
                typedef typename NormType::ScalarType S;
                typedef typename NormType::SAddition  SAddition;

                inline explicit Code() :
                Object(),
                sadd(),
                szero(0),
                tzero(0)
                {
                }
                

                inline virtual ~Code() noexcept
                {
                }

                inline bool make(Writable<T> &v)
                {
                    // check norm
                    const S den = NormType::Slow(sadd,v);
                    if(den<=szero) {
                        v.ld(tzero);
                        return false;
                    }

                    // normalize while counting signs
                    const size_t dims = v.size();
                    size_t       np=0;
                    size_t       nn=0;
                    size_t       nz=0;
                    for(size_t i=dims;i>0;--i)
                    {
                        T &coord = v[i];
                        switch( Sign::Of(coord,tzero) )
                        {
                            case Negative:
                                assert(coord<tzero);
                                ++nn;
                                coord /= den;
                                break;

                            case __Zero__:
                                ++nz;
                                break;

                            case Positive: assert(coord>tzero);
                                ++np;
                                coord /= den;
                                break;
                        }
                    }





                    return true;
                }


                SAddition sadd;
                const S   szero;
                const T   tzero;

            private:
                Y_Disable_Copy_And_Assign(Code);
            };

#define real_t float
#include "univocal.hxx"
#undef real_t

#define real_t double
#include "univocal.hxx"
#undef real_t


#define real_t long double
#include "univocal.hxx"
#undef real_t


#define real_t XReal<float>
#include "univocal.hxx"
#undef real_t

#define real_t XReal<double>
#include "univocal.hxx"
#undef real_t


#define real_t XReal<long double>
#include "univocal.hxx"
#undef real_t

        }
    }
}

