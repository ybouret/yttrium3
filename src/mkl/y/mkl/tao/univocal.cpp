#include "y/mkl/tao/univocal.hpp"
#include "y/mkl/tao/norm.hpp"
#include "y/exception.hpp"

namespace Yttrium
{

    namespace MKL
    {

        namespace Tao
        {

            static const char UnivocalCallSign[] = "Tao::Univocal";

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
                    SignType     first = __Zero__;
                    for(size_t i=dims;i>0;--i)
                    {
                        T &coord = v[i];
                        switch( Sign::Of(coord,tzero) )
                        {
                            case Negative:
                                assert(coord<tzero);
                                ++nn;
                                coord /= den;
                                first = Negative;
                                break;

                            case __Zero__:
                                break;

                            case Positive: assert(coord>tzero);
                                ++np;
                                coord /= den;
                                first = Positive;
                                break;
                        }
                    }

                    
                    if(__Zero__==first) throw Specific::Exception(UnivocalCallSign,"unexpected zero first sign");
                    assert(Negative==first||Positive==first);

                    bool makeOpposite = false;
                    switch( Sign::Of(np,nn) )
                    {
                        case Negative:
                            assert(np<nn);
                            makeOpposite = true;
                            break;

                        case __Zero__:
                            assert(np==nn);
                            makeOpposite = (Negative==first);
                            break;

                        case Positive:
                            assert(np>nn);
                            break;
                    }


                    if(makeOpposite)
                    {
                        for(size_t i=dims;i>0;--i)
                        {
                            T &coord = v[i];
                            coord = -coord;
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

