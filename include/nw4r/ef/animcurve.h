#ifndef NW4R_EF_ANIM_CURVE_H
#define NW4R_EF_ANIM_CURVE_H
#include <nw4r/types_nw4r.h>

namespace nw4r {
namespace ef {

// Forward declarations
class Particle;

void AnimCurveExecuteU8(u8* mCmdList, u8* target, u32 tick, u16 randomSeed,
                        u32 life);

void AnimCurveExecuteF32(u8* mCmdList, f32* target, u32 tick, u16 randomSeed,
                         u32 life);

void AnimCurveExecuteRotate(u8* mCmdList, f32* target, u32 tick, u16 randomSeed,
                            u32 life);

void AnimCurveExecuteTexture(u8* mCmdList, Particle* pp, u32 tick,
                             u16 randomSeed, u32 life);

void AnimCurveExecuteChild(u8* mCmdList, Particle* pp, u32 tick, u16 randomSeed,
                           u32 life);

void AnimBakedExecuteU8(u8* mCmdList, u8* target, u32 tick, u32 life);
void AnimBakedExecuteF32(u8* mCmdList, f32* target, u32 tick, u32 life);

} // namespace ef
} // namespace nw4r

#endif
