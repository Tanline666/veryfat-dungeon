#include <nw4r/snd.h>

namespace nw4r {
namespace snd {

Sound3DListener::Sound3DListener()
    : mInteriorSize(1.0f),
      mMaxVolumeDistance(1.0f),
      mUnitDistance(1.0f),
      mResetMatrixFlag(TRUE),
      mUserParam(NULL),
      mUnitBiquadFilterValue(0.5f),
      mMaxBiquadFilterValue(1.0f),
      mPosition(0.0f, 0.0f, 0.0f),
      mVelocity(0.0f, 0.0f, 0.0f) {
    math::MTX34Zero(&mMtx);
}

void Sound3DListener::SetMatrix(const math::MTX34& mtx) {
    math::VEC3 oldPos = mPosition;
    CalcPositionFromMatrix(mtx, &mPosition);

    if (mResetMatrixFlag) {
        mMtx = mtx;
        mResetMatrixFlag = FALSE;
    } else {
        mMtx = mtx;
        math::VEC3Sub(&mVelocity, &mPosition, &oldPos);
    }
}

void Sound3DListener::CalcPositionFromMatrix(const math::MTX34& mtx,
                                             math::VEC3* pos) {
    pos->x = -(mtx._00 * mtx._03 + mtx._10 * mtx._13 + mtx._20 * mtx._23);
    pos->y = -(mtx._01 * mtx._03 + mtx._11 * mtx._13 + mtx._21 * mtx._23);
    pos->z = -(mtx._02 * mtx._03 + mtx._12 * mtx._13 + mtx._22 * mtx._23);
}

void Sound3DListener::SetInteriorSize(f32 interiorSize) {
    NW4R_ASSERT(interiorSize > 0.0f, 80);
    mInteriorSize = interiorSize;
}

void Sound3DListener::SetMaxVolumeDistance(f32 maxVolumeDistance) {
    NW4R_ASSERT(maxVolumeDistance >= 0.0f, 86);
    mMaxVolumeDistance = maxVolumeDistance;
}

void Sound3DListener::SetUnitDistance(f32 unitDistance) {
    NW4R_ASSERT(unitDistance > 0.0f, 92);
    mUnitDistance = unitDistance;
}

} // namespace snd
} // namespace nw4r
