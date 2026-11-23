#ifndef NW4R_G3D_TRANSFORM_H
#define NW4R_G3D_TRANSFORM_H

#include <nw4r/math.h>

namespace nw4r {
namespace g3d {
namespace detail {

bool CalcViewNrmMtx(math::MTX33* pOut, const math::MTX34* pV);

} // namespace detail
} // namespace g3d
} // namespace nw4r

#endif
