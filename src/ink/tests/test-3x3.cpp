#include "y/ink/3x3/collect.hpp"
#include "y/ink/image/formats.hpp"
#include "y/utest/run.hpp"
#include "y/color/conversion.hpp"


namespace Yttrium
{
    namespace Ink
    {

    }
}

using namespace Yttrium;



Y_UTEST(3x3)
{
    Concurrent::Engine engine = Concurrent::SIMD::InParallel(0);
    Ink::Broker        broker(engine);
    Ink::Formats     & IMG = Ink::Formats::Std();

    Ink::Collect3x3<float> c3x3;

    std::cerr << "Count="  << Ink::Metrics3x3::Count << std::endl;
    std::cerr << "Median=" << Ink::Metrics3x3::Count/2 << std::endl;

    if(argc>1)
    {
        const Ink::Image     img = IMG.load(argv[1],0);
        Ink::Pixmap<float>   gsf(img.w,img.h);
        Ink::Pixmap<uint8_t> gsu(img.w,img.h);
        Ink::Pixmap<float>   tmpf(img.w,img.h);

        IMG.save(img, "img.png", 0);

        Ink::Ops::Convert(broker,gsf,Color::Convert::RGBATo<float>,img);
        IMG.saveGrayScale(broker,gsf,"gsf.png",0);

        Ink::Ops::Convert(broker,gsu,Color::Convert::RGBATo<uint8_t>,img);
        IMG.saveGrayScale(broker,gsu,"gsu.png",0);

        
        Ink::Pixmap<float> out(img.w,img.h);

        c3x3.erode(broker,out,gsf);
        IMG.saveGrayScale(broker,out,"erode.png",0);


        c3x3.dilate(broker,out,gsf);
        IMG.saveGrayScale(broker,out,"dilate.png",0);

        c3x3.despeckle(broker,out,gsf);
        IMG.saveGrayScale(broker,out,"despeckle.png",0);

    }
}
Y_UDONE()

