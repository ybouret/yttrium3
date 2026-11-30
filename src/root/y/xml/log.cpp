
#include "y/xml/log.hpp"
#include "y/core/indent.hpp"
#include <iostream>

namespace Yttrium
{
    namespace XML
    {
        Log:: Log(std::ostream &output,
                  bool &        verbosity) noexcept :
        os(output),
        verbose(verbosity),
        level(0)
        {

        }

        Log:: ~Log() noexcept
        {
        }

        size_t Log:: Space(const size_t n) noexcept
        {
            return n<<IndentShift;
        }

        size_t Log:: space() const noexcept
        {
            return Space(level);
        }

        std::ostream & Log:: Indent(std::ostream &out, const size_t n)
        {
            return Core::Indent(out,Space(n),' ');
        }

        std::ostream & Log:: operator()(void) noexcept
        {
            return Indent(os,level);
        }

        std::ostream & Log:: operator*() noexcept
        {
            return os;
        }

    }

}

