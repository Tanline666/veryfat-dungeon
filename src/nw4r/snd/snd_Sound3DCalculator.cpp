#include <nw4r/types_nw4r.h>

#include <nw4r/snd.h>

namespace nw4r {
namespace snd {
namespace {

/**
 * Solves the linear equation:
 *         a*x + b*y + c = d
 *
 * Where:
 *         a = dFactor - cFactor
 *         b = dAngle - cAngle
 *         c = cAngle * cFactor
 *         d = dAngle * dFactor
 */
inline f32 SolveLinerFunction(f32 x, f32 dAngle, f32 cAngle, f32 dFactor,
                              f32 cFactor) { // typo
    if (dAngle == cAngle) {
        return (dFactor + cFactor) / 2;
    }

    f32 b = dAngle - cAngle;

    return x * (cFactor - dFactor) / b +
           (dAngle * dFactor - cAngle * cFactor) / b;
}

} // namespace

void Sound3DCalculator::CalcVolumeAndPriority(const Sound3DManager& manager,
                                              const Sound3DListener& listener,
                                              const Sound3DParam& actorParam,
                                              f32* volumePtr,
                                              int* priorityPtr) {

    math::VEC3 pos;
    math::VEC3Sub(&pos, &actorParam.position, &listener.GetPosition());
    const f32 actorDistance = nw4r::math::VEC3Len(&pos);

    CalcVolumeAndPriorityImpl(
        actorDistance, static_cast<DecayCurve>(actorParam.decayCurve),
        static_cast<f32>(actorParam.decayRatio) / 256.0f,
        manager.GetMaxPriorityReduction(), listener.GetMaxVolumeDistance(),
        listener.GetUnitDistance(), volumePtr, priorityPtr);
}

void Sound3DCalculator::CalcVolumeAndPriorityImpl(
    f32 actorDistance, DecayCurve decayCurve, f32 decayRatio,
    int maxPriorityReduction, f32 maxVolumeDistance, f32 unitDistance,
    f32* volumePtr, int* priorityPtr) {

    f32 volume = 1.0f;

    if (actorDistance > maxVolumeDistance) {
        switch (decayCurve) {
        case DECAY_CURVE_LOG:
            volume = std::pow(decayRatio, (actorDistance - maxVolumeDistance) /
                                              unitDistance);
            break;
        case DECAY_CURVE_LINEAR:
            volume = 1.0f - (actorDistance - maxVolumeDistance) / unitDistance *
                                (1.0f - decayRatio);
            if (volume < 0.0f) {
                volume = 0.0f;
            }
            break;
        }
    }
    *volumePtr = volume;
    *priorityPtr = -static_cast<int>((1.0f - volume) * maxPriorityReduction);
}
} // namespace snd
} // namespace nw4r
