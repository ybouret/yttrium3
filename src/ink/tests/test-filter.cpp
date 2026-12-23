#include "y/ink/filter/apply.hpp"
#include "y/utest/run.hpp"

#include "y/ink/filter/sobel3.hpp"
#include "y/ink/filter/sobel5.hpp"
#include "y/ink/filter/sobel7.hpp"

using namespace Yttrium;

Y_UTEST(filter)
{
    Y_PRINTV( Ink::FilterCore::GetDelta(1) );
    Y_PRINTV( Ink::FilterCore::GetDelta(9) );
    Y_PRINTV( Ink::FilterCore::GetDelta(25) );
    Y_PRINTV( Ink::FilterCore::GetDelta(49) );

    Ink::Filter<float> sobel3y( Y_Ink_Filter_Straight(Ink::Sobel3) );
    Ink::Filter<float> sobel3x( Y_Ink_Filter_Transpose(Ink::Sobel3) );

    sobel3y.display(std::cerr << "sobel3y=" << std::endl );
    sobel3x.display(std::cerr << "sobel3x=" << std::endl);

    Ink::Filter<float> sobel5y( Y_Ink_Filter_Straight(Ink::Sobel5) );
    Ink::Filter<float> sobel5x( Y_Ink_Filter_Transpose(Ink::Sobel5) );

    sobel5y.display(std::cerr << "sobel5y=" << std::endl,4);
    sobel5x.display(std::cerr << "sobel5x=" << std::endl,4);


    Ink::Filter<float> sobel7y( Y_Ink_Filter_Straight(Ink::Sobel7) );
    Ink::Filter<float> sobel7x( Y_Ink_Filter_Transpose(Ink::Sobel7) );

    sobel7y.display(std::cerr << "sobel7y=" << std::endl,6);
    sobel7x.display(std::cerr << "sobel7x=" << std::endl,6);

}
Y_UDONE()
