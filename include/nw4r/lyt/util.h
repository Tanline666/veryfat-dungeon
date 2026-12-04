#ifndef NW4R_LYT_UTIL_H
#define NW4R_LYT_UTIL_H

#include <nw4r/types_nw4r.h>

namespace nw4r {
namespace lyt {
class Group;
class AnimTransform;

void BindAnimation(Group* pGroup, AnimTransform* pAnimTrans,
                   bool bRecursive = TRUE, bool bDisable = FALSE);
} // namespace lyt
} // namespace nw4r

#endif
