#include "y/ink/filter/apply.hpp"
#include "y/utest/run.hpp"

#include "y/ink/filter/sobel3.hpp"
#include "y/ink/filter/sobel5.hpp"
#include "y/ink/filter/sobel7.hpp"

using namespace Yttrium;

Y_UTEST(filter)
{
    Y_PRINTV( Ink::FilterCore::GetLayout(1) );
    Y_PRINTV( Ink::FilterCore::GetLayout(9) );
    Y_PRINTV( Ink::FilterCore::GetLayout(25) );
    Y_PRINTV( Ink::FilterCore::GetLayout(49) );

    Ink::Filter<float> sobel3y( Y_Ink_Filter("sobel3y",Ink::Sobel3) );
    Ink::Filter<float> sobel3x( Y_Ink_Filter_Transpose("sobel3x",Ink::Sobel3) );

    sobel3y.display(std::cerr);
    sobel3x.display(std::cerr);


    Ink::Filter<float> sobel5y( Y_Ink_Filter("sobel5y",Ink::Sobel5) );
    Ink::Filter<float> sobel5x( Y_Ink_Filter_Transpose("sobel5x",Ink::Sobel5) );

    sobel5y.display(std::cerr);
    sobel5x.display(std::cerr);

    Ink::Filter<float> sobel7y( Y_Ink_Filter("sobel7y",Ink::Sobel7) );
    Ink::Filter<float> sobel7x( Y_Ink_Filter_Transpose("sobel7x",Ink::Sobel7) );

    sobel7y.display(std::cerr);
    sobel7x.display(std::cerr);


}
Y_UDONE()
