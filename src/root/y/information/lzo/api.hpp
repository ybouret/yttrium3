//! \file

#ifndef Y_Information_LZO_Included
#define Y_Information_LZO_Included 1

#include "y/singleton.hpp"
#include "y/concurrent/life-time.hpp"
#include "y/object/counted.hpp"

namespace Yttrium
{
    namespace Information
    {

        //______________________________________________________________________
        //
        //
        //
        //! miniLZO interface
        //
        //
        //______________________________________________________________________
        class LZO : public Singleton<LZO,ClassLockPolicy>
        {
        public:
            //__________________________________________________________________
            //
            //
            // Definitions
            //
            //__________________________________________________________________
            static const char * const CallSign;     //!< "LZO"
            static const Longevity    LifeTime = 0; //!< alias

            class Codec : public CountedObject
            {
            public:
                class Code;

                explicit Codec();
                virtual ~Codec() noexcept;

            private:
                Y_Disable_Copy_And_Assign(Codec);
                Code * const code;
            };

            size_t outputLengthFor(const size_t InputLength);

        private:
            Y_Disable_Copy_And_Assign(LZO);               //!< discarded
            friend class Singleton<LZO,ClassLockPolicy>;
            explicit LZO();          //!< setup
            virtual ~LZO() noexcept; //!< cleanup
        };

    }
}

#endif // !Y_Information_LZO_Included

