#ifndef NW4R_SND_SOUND_3D_ENGINE_H
#define NW4R_SND_SOUND_3D_ENGINE_H

#include <nw4r/snd/Sound3DCalculator.h>
#include <nw4r/snd/Sound3DManager.h>

namespace nw4r {
namespace snd {
class Sound3DEngine : public detail::Sound3DEngineInterface {
public:
    Sound3DEngine();
    virtual ~Sound3DEngine() {} //!< // at 0x8

    void SetCalcPanParam(const Sound3DCalculator::CalcPanParam& calcPanParam) {
        mCalcPanParam = calcPanParam;
    }
    const Sound3DCalculator::CalcPanParam& GetCalcPanParam() const {
        return mCalcPanParam;
    }

protected:
    virtual void
    UpdateAmbientParam(const Sound3DManager* sound3DManager,
                       const Sound3DParam* sound3DParam, u32 soundId,
                       u32 updateFlag,
                       SoundAmbientParam* amhientParam); //!< // at 0xC

    virtual int GetRequiredVoiceOutCount(const Sound3DManager* sound3DManager,
                                         const Sound3DParam* sound3DParam,
                                         u32 soundId);

private:
    virtual int GetAmbientPriority(const Sound3DManager* sound3DManager,
                                   const Sound3DParam* sound3DParam,
                                   u32 soundId);
    virtual void UpdateAmbientParam(const Sound3DManager* sound3DManager,
                                    const Sound3DParam* sound3DParam,
                                    u32 soundId, int voiceOutCount,
                                    SoundAmbientParam* ambientParam);

private:
    Sound3DCalculator::CalcPanParam mCalcPanParam;
};
} // namespace snd
} // namespace nw4r

#endif
