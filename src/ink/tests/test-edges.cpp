#include "y/ink/image/formats.hpp"
#include "y/ink/edges/gradient.hpp"
#include "y/color/conversion.hpp"
#include "y/color/ramp.hpp"
#include "y/ink/ops/convert.hpp"
#include "y/ink/filter/sobel3.hpp"
#include "y/ink/filter/sobel5.hpp"
#include "y/ink/filter/sobel7.hpp"
#include "y/color/x11.hpp"
#include "y/stream/libc/output.hpp"


#include "y/ink/image/points.hpp"
#include "y/ink/edges/blob.hpp"


#include "y/utest/run.hpp"

using namespace Yttrium;


Y_UTEST(edges)
{
    Concurrent::Engine engine = Concurrent::SIMD::InParallel(0);
    Ink::Broker        broker(engine);
    Ink::Formats     & IMG = Ink::Formats::Std();

    static const Color::RGBA32 rampColors[] = { Y_Black, Y_Blue, Y_Red, Y_White };
    const Color::Ramp          rampBase("ramp",rampColors,sizeof(rampColors)/sizeof(rampColors[0]));

    if(argc>1)
    {
        // load image
        const String       imgName = argv[1];
        const Ink::Image   img     = IMG.load(imgName,0);
        IMG.save(img, "img.png", 0);

        // make grayscale
        Ink::Pixmap<float> gs(img.w,img.h);
        Ink::Ops::Convert(broker,gs,Color::Convert::RGBATo<float>,img);
        IMG.saveGrayScale(broker,gs,"img-gs.png",0);


        Ink::Gradient                grad(img.w,img.h);
        Ink::Gradient::FiltersHandle gfh3 = Ink::Gradient::FiltersType::Create<Ink::Sobel3>("sobel3");
        Ink::Gradient::FiltersHandle gfh5 = Ink::Gradient::FiltersType::Create<Ink::Sobel5>("sobel5");

        grad.of(gs,broker,gfh5);

        {
            const Color::RampOf<float> ramp(rampBase,0,grad.gmax);
            IMG.save(broker,ramp,grad,"img-grad.png",0);
        }

        Ink::LMO_Map   lmo(img.w,img.h);
        Ink::Histogram H;
        const uint8_t threshold = grad.keepLocalMaxima(broker,lmo,H);
        std::cerr << "threshold = " << unsigned(threshold) << std::endl;

        IMG.saveGrayScale(broker,lmo,"img-lmo.png",0);
        {
            OutputFile fp("img-hist.txt");
            H.save(fp);
        }

        const Ink::Region region = grad.threshold(broker,lmo,threshold/2,threshold);
        IMG.saveGrayScale(broker,lmo,"img-thr.png",0);


        Ink::Pixmap<uint8_t> binary(img.w,img.h);
        for(unit_t j=0;j<img.h;++j)
        {
            for(unit_t i=0;i<img.w;++i)
            {
                if(lmo(j)(i)) binary(j)(i) = 0xff;
            }
        }
        IMG.saveGrayScale(broker,binary,"img-bin.png",0);


        Ink::PCache    pc;
        Ink::Pixmap<size_t> bmap(img.w,img.h);
        for(unit_t j=region.lower.y;j<=region.upper.y;++j)
        {
            for(unit_t i=region.lower.x;i<=region.upper.x;++i)
            {
                if( !bmap(j)(i) && lmo(j)(i) )
                {
                    Ink::Blob * blob = Ink::Blob::Build(1,pc,bmap, Ink::Point(i,j), lmo);

                    delete blob;
                }
            }
        }



    }


}
Y_UDONE()


