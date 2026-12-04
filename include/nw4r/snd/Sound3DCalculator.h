#ifndef NW4R_SND_SOUND_3D_CALCULATOR_H
#define NW4R_SND_SOUND_3D_CALCULATOR_H

#include <nw4r/types_nw4r.h>

#include <nw4r/math.h>

namespace nw4r {
namespace snd {
class Sound3DManager;
class Sound3DListener;
struct Sound3DParam;

class Sound3DCalculator {
public:
    struct CalcPanParam {
        f32 speakerAngleStereo;
        f32 frontSpeakerAngleDpl2;
        f32 rearSpeakerAngleDpl2;
        f32 surroundPanOffset;

        CalcPanParam()
            : speakerAngleStereo(NW4R_MATH_PI / 4.0f),
              frontSpeakerAngleDpl2(NW4R_MATH_PI / 6.0f),
              rearSpeakerAngleDpl2(NW4R_MATH_PI * 2.0f / 3.0f),
              surroundPanOffset(0.0f) {}
    };

    enum DecayCurve {
        DECAY_CURVE_LOG = 1,
        DECAY_CURVE_LINEAR = 2,
    };

    static void CalcVolumeAndPriority(const Sound3DManager& manager,
                                      const Sound3DListener& listener,
                                      const Sound3DParam& actorParam,
                                      f32* volumePtr, int* priorityPtr);

private:
    static void CalcVolumeAndPriorityImpl(f32 actorDistance,
                                          DecayCurve decayCurve, f32 decayRatio,
                                          int maxPriorityReduction,
                                          f32 maxVolumeDistance,
                                          f32 unitDistance, f32* volumePtr,
                                          int* priorityPtr);
};
} // namespace snd
} // namespace nw4r

#endif
