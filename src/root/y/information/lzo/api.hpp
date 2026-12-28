//! \file

#ifndef Y_Information_LZO_Included
#define Y_Information_LZO_Included 1

#include "y/singleton.hpp"
#include "y/concurrent/life-time.hpp"

namespace Yttrium
{
    namespace Information
    {

        class LZO : public Singleton<LZO,ClassLockPolicy>
        {
        public:
            static const char * const CallSign; //!< "LZO"
            static const Longevity    LifeTime = 0; //!< alias

            size_t workSize(const size_t inputSize);

        private:
            Y_Disable_Copy_And_Assign(LZO);
            friend class Singleton<LZO,ClassLockPolicy>;
            explicit LZO();
            virtual ~LZO() noexcept;
        };

    }
}

#endif // !Y_Information_LZO_Included

