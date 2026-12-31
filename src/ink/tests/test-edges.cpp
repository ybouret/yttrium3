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
#include "y/container/sequence/vector.hpp"

#include "y/ink/edges/blobs.hpp"

#include "y/core/rand.hpp"
#include "y/random/shuffle.hpp"

#include "y/utest/run.hpp"

using namespace Yttrium;


Y_UTEST(edges)
{
    Core::Rand         ran;
    Concurrent::Engine engine = Concurrent::SIMD::InParallel(0);
    Ink::Broker        broker(engine);
    Ink::Formats     & IMG = Ink::Formats::Std();

    static const Color::RGBA32 rampColors[] = { Y_Black, Y_Blue, Y_Red, Y_White };
    const Color::Ramp          rampBase("ramp",rampColors,sizeof(rampColors)/sizeof(rampColors[0]));

    std::cerr << "Building Color Map..." << std::endl;
    Vector<Ink::RGBA> cmap;
    for(size_t i=0;i<Color::X11::Count;++i)
    {
        const Color::X11 &c   = Color::X11::Table[i];
        const Ink::RGBA   color(c.r,c.g,c.b);
        if( Color::Convert::RGBATo<float>(color) >= 0.5f )
            cmap << color;
    }

    Random::Shuffle(ran, cmap(), cmap.size());



    if(argc>1)
    {
        // load image
        const String       imgName = argv[1];
        std::cerr << "loading " << imgName << std::endl;
        const Ink::Image   img     = IMG.load(imgName,0);
        std::cerr << "saving as img.png" << std::endl;
        IMG.save(img, "img.png", 0);

        // make grayscale
        Ink::Pixmap<float> gs(img.w,img.h);
        std::cerr << "convert to grayscale" << std::endl;
        Ink::Ops::Convert(broker,gs,Color::Convert::RGBATo<float>,img);
        std::cerr << "saving as img-gs.png" << std::endl;
        IMG.saveGrayScale(broker,gs,"img-gs.png",0);

        std::cerr << "create grad" << std::endl;
        Ink::Gradient                grad(img.w,img.h);
        std::cerr << "create sobel3" << std::endl;
        Ink::Gradient::FiltersHandle gfh3 = Ink::Gradient::FiltersType::Create<Ink::Sobel3>("sobel3");
        std::cerr << "create sobel5" << std::endl;
        Ink::Gradient::FiltersHandle gfh5 = Ink::Gradient::FiltersType::Create<Ink::Sobel5>("sobel5");

        std::cerr << "compute gradient" << std::endl;
        grad.of(gs,broker,gfh5);

        {
            const Color::RampOf<float> ramp(rampBase,0,grad.gmax);
            std::cerr << "saving as img-grad.png" << std::endl;
            IMG.save(broker,ramp,grad,"img-grad.png",0);
        }

        std::cerr << "create lmo" << std::endl;
        Ink::LMO_Map   lmo(img.w,img.h);
        Ink::Histogram H;
        const uint8_t threshold = grad.keepLocalMaxima(broker,lmo,H);
        std::cerr << "threshold = " << unsigned(threshold) << std::endl;
        std::cerr << "saving as img-lmo.png" << std::endl;
        IMG.saveGrayScale(broker,lmo,"img-lmo.png",0);
        {
            OutputFile fp("img-hist.txt");
            H.save(fp);
        }

        std::cerr << "apply thresholding..." << std::endl;
        const Ink::Region region = grad.threshold(broker,lmo,(uint8_t)(threshold>>1),threshold);
        std::cerr << "saving as img-thr.png" << std::endl;
        IMG.saveGrayScale(broker,lmo,"img-thr.png",0);


        Ink::Blobs          blobs;
        Ink::Pixmap<size_t> bmap(img.w,img.h);
        blobs(broker,bmap,region,lmo);


        IMG.save(cmap, broker, bmap, "img-blobs.png", 0);


    }


}
Y_UDONE()


