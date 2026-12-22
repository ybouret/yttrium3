#include "y/ink/filter/apply.hpp"
#include "y/utest/run.hpp"

#include "y/ink/filter/sobel3.hpp"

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

}
Y_UDONE()
