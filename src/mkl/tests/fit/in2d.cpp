
#include "y/mkl/fit/least-squares.hpp"
#include "y/mkl/fit/samples.hpp"
#include "y/utest/run.hpp"

#include "y/mkl/v2d.hpp"
#include "y/core/rand.hpp"
#include "y/core/hsort.hpp"

using namespace Yttrium;
using namespace MKL;

namespace
{
    typedef V2D<float> vertex;

    class CircleFunction : public Fit::OrdinaryFunction<float,vertex>
    {
    public:

        inline explicit CircleFunction() noexcept
        {
        }

        inline virtual ~CircleFunction() noexcept
        {
        }

        inline virtual
        vertex get(const float &theta, const Fit::Variables &vars, const Readable<float> &aorg)
        {
            const float xc = vars["xc"][aorg];
            const float yc = vars["yc"][aorg];
            const float r0 = vars["r0"][aorg];
            return vertex( xc+r0 * cos(theta), yc+r0 * sin(theta) );
        }

        static inline float Noise( Core::Rand & ran ) noexcept
        {
            return 1.0f + 0.02f * ( ran() - 0.5f );
        }

        static inline
        void Generate(Core::Rand &ran,
                      const float r0,
                      const float xc,
                      const float yc,
                      Vector<float> &t,
                      Vector<vertex> &p)
        {
            for(size_t i=20+ ran.leq<size_t>(20);i>0;--i)
            {
                const float theta = 6.28f * ran();
                t << theta;
                p << vertex( xc+ r0 * Noise(ran) * cos(theta), yc+ r0 * Noise(ran) * sin(theta) );

            }

            Core::HSort::Make(t(),t.size(), Sign::Increasing<float>, p());

        }


    private:
        Y_Disable_Copy_And_Assign(CircleFunction);
    };


    class CircleGradient : public Fit::OrdinaryGradient<float,vertex>
    {
    public:

        inline explicit CircleGradient() noexcept : v0(0,0)
        {
        }

        inline virtual ~CircleGradient() noexcept
        {
        }

        virtual vertex get(Writable<vertex> &dFda, const float &theta, const Fit::Variables &vars, const Readable<float> &aorg, const Readable<bool> &used)
        {
            const Fit::Variable &_xc = vars["xc"];
            const Fit::Variable &_yc = vars["yc"];
            const Fit::Variable &_r0 = vars["r0"];

            const float xc = _xc[aorg];
            const float yc = _yc[aorg];
            const float r0 = _r0[aorg];


            dFda.ld(v0);

            const float c = cos(theta);
            const float s = sin(theta);

            if(_xc[used])
                _xc[dFda] = vertex(1,0);

            if(_yc[used])
                _yc[dFda] = vertex(0,1);

            if(_r0[used])
                _r0[dFda] = vertex(c,s);

            return vertex( xc + r0*c, yc + r0*s );
        }

        const vertex v0;

    private:
        Y_Disable_Copy_And_Assign(CircleGradient);
    };



}

Y_UTEST(fit_in2d)
{

    Core::Rand     ran;
    Vector<float>  t1;
    Vector<vertex> p1;
    Vector<float>  t2;
    Vector<vertex> p2;
    const float    r0 = 0.1f + 5.0f * ran();
    const float    x1 = 10.0f * ran() - 5.0f;
    const float    y1 = 10.0f * ran() - 5.0f;
    const float    x2 = 10.0f * ran() - 5.0f;
    const float    y2 = 10.0f * ran() - 5.0f;
    Y_PRINTV(r0);
    CircleFunction::Generate(ran,r0,x1,y1,t1,p1);
    CircleFunction::Generate(ran,r0,x2,y2,t2,p2);



    Fit::Samples<float,vertex>   SA("circles");
    Fit::Sample<float,vertex>  & S1 = SA("circle1", t1(), p1(), t1.size() );
    Fit::Sample<float,vertex>  & S2 = SA("circle2", t2(), p2(), t2.size() );

    SA.vars << "r0" << "x1" << "y1" << "x2" << "y2";
    Fit::LeastSquares<float,vertex> fit;
    bool                            verbose = true;
    XML::Log                        xml(std::cerr,verbose);
    CircleFunction                  F;
    CircleGradient                  G;
    const size_t                    nvar = SA.vars.span;
    CxxArray<float>                 aorg(nvar);
    CxxArray<bool>                  used(nvar,true);

    S1.vars << SA.vars["r0"];
    S1.vars("xc",SA.vars["x1"]);
    S1.vars("yc",SA.vars["y1"]);


    S2.vars << SA.vars["r0"];
    S2.vars("xc",SA.vars["x2"]);
    S2.vars("yc",SA.vars["y2"]);


    SA.vars["r0"][aorg] = 0.1f;
    SA.vars["r0"][used] = false;

    const float D2S1 = fit.D2(S1,F,aorg);
    Y_PRINTV(D2S1);
    S1.autoSave();

    const float D2S2 = fit.D2(S2,F,aorg);
    Y_PRINTV(D2S2);
    S2.autoSave();


    fit(xml,S1,F,G,aorg,used);
    S1.autoSave();

    fit(xml,S2,F,G,aorg,used);
    S2.autoSave();

    used.ld(false);
    SA.vars["r0"][used] = true;

    fit(xml,SA,F,G,aorg,used);

    used.ld(true);
    fit(xml,SA,F,G,aorg,used);

    Y_PRINTV(S1.vars);
    Y_PRINTV(S2.vars);
    Y_PRINTV(SA.vars);

    SA.vars.display(std::cerr, 0, aorg, 0) << std::endl;
    S1.autoSave();
    S2.autoSave();
    




}
Y_UDONE()

