
//! \file

#ifndef Y_Ink_Edges_Core_Included
#define Y_Ink_Edges_Core_Included 1

#include "y/config/setup.hpp"

namespace Yttrium
{
    namespace Ink
    {

        class CoreEdges
        {
        public:
            static const uint8_t None = 0;      //!< below lower threshold
            static const uint8_t Weak = 127;    //!< between thresholds
            static const uint8_t Full = 255;    //!< above upper threshold


            explicit CoreEdges() noexcept;
            virtual ~CoreEdges() noexcept;
            
        private:
            Y_Disable_Copy_And_Assign(CoreEdges);
        };
    }

}

#endif // !Y_Ink_Edges_Core_Included

