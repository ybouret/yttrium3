
//! \file

#ifndef Y_Ink_Image_Points_Included
#define Y_Ink_Image_Points_Included 1

#include "y/ink/area.hpp"
#include "y/handy/joint/heavy/list.hpp"
#include "y/threading/multi-threaded-object.hpp"

namespace Yttrium
{
    namespace Ink
    {

        typedef Handy::JointHeavyList<Point,MultiThreadedObject> Points;
        typedef Points::NodeType                                 PNode;
        typedef Points::CacheType                                PCache;

        
    }

}



#endif // !Y_Ink_Image_Points_Included
