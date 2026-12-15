#include "y/apex/natural.hpp"
#include "y/utest/run.hpp"
#include "y/ascii/convert.hpp"

using namespace Yttrium;

Y_UTEST(apex_factorial)
{
	using Apex::natural_t;

	for (int i = 1; i < argc; ++i)
	{
		const natural_t n = ASCII::Convert::To<natural_t>(argv[i], "n", 0);
		const apn       f = apn::Factorial(n);
		std::cerr << n << "! = " << f << std::endl;
	}
}
Y_UDONE()
