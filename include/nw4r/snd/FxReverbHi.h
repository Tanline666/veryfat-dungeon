#ifndef NW4R_SND_FX_REVERB_HI_H
#define NW4R_SND_FX_REVERB_HI_H
#include <nw4r/types_nw4r.h>

#include <nw4r/snd/AxfxImpl.h>
#include <nw4r/snd/FxBase.h>

#include <revolution/AXFX.h>

namespace nw4r {
namespace snd {

enum FxReverbEarlyReflectionMode {
    FX_REVERB_EARLY_REFLECTION_5MS = 0,
    FX_REVERB_EARLY_REFLECTION_10MS = 1,
    FX_REVERB_EARLY_REFLECTION_15MS = 2,
    FX_REVERB_EARLY_REFLECTION_20MS = 3,
    FX_REVERB_EARLY_REFLECTION_25MS = 4,
    FX_REVERB_EARLY_REFLECTION_30MS = 5,
    FX_REVERB_EARLY_REFLECTION_35MS = 6,
    FX_REVERB_EARLY_REFLECTION_40MS = 7,
};

enum FxReverbFusedMode {
    FX_REVERB_FUSED_OLD_AXFX = 0,
    FX_REVERB_FUSED_METAL_TANK = 1,
    FX_REVERB_FUSED_SMALL_ROOM = 2,
    FX_REVERB_FUSED_LARGE_ROOM = 3,
    FX_REVERB_FUSED_HALL = 4,
    FX_REVERB_FUSED_CAVERNOUS = 5,
};

namespace detail {
struct FxReverbHiParam {
    f32 preDelayTime;                      // at 0x0
    f32 fusedTime;                         // at 0x4
    f32 coloration;                        // at 0x8
    f32 damping;                           // at 0xC
    f32 crosstalk;                         // at 0x10
    f32 outGain;                           // at 0x14
    FxReverbEarlyReflectionMode earlyMode; // at 0x18
    f32 preDelayTimeMax;                   // at 0x1C
    FxReverbFusedMode fusedMode;
    f32 earlyGain;
    f32 fusedGain;

    FxReverbHiParam()
        : preDelayTime(0.02f),
          fusedTime(3.0f),
          coloration(0.6f),
          damping(0.4f),
          crosstalk(0.1f),
          outGain(1.0f),
          earlyMode(FX_REVERB_EARLY_REFLECTION_30MS),
          preDelayTimeMax(0.02f),
          fusedMode(FX_REVERB_FUSED_OLD_AXFX),
          earlyGain(0.0f),
          fusedGain(1.0f) {}
};
}; // namespace detail

class FxReverbHi : public FxBase {
public:
    static const float PRE_DELAY_TIME_MAX_MIN; // 0.0 sec
    static const float PRE_DELAY_TIME_MIN;     // 0.0 sec
    static const float FUSED_TIME_MIN;         // 0.0 sec
    static const float COLORATION_MIN;         // 0.0
    static const float COLORATION_MAX;         // 1.0
    static const float DAMPING_MIN;            // 0.0
    static const float DAMPING_MAX;            // 1.0
    static const float CROSSTALK_MIN;          // 0.0
    static const float CROSSTALK_MAX;          // 1.0
    static const float EARLY_GAIN_MIN;         // 0.0
    static const float EARLY_GAIN_MAX;         // 1.0
    static const float FUSED_GAIN_MIN;         // 0.0
    static const float FUSED_GAIN_MAX;         // 1.0
    static const float OUT_GAIN_MIN;           // 0.0
    static const float OUT_GAIN_MAX;           // 1.0

    // I am lazy
    typedef detail::FxReverbHiParam ReverbHiParam;

private:
    static const int AUX_BUFFER_SIZE = 384;

public:
    FxReverbHi();

    virtual ~FxReverbHi() {
        Shutdown();
        ReleaseWorkBuffer();
    } // at 0x8

    virtual bool StartUp();  // at 0xC
    virtual void Shutdown(); // at 0x10

    virtual void UpdateBuffer(int channels, void** ppBuffer, u32 size,
                              SampleFormat format, f32 sampleRate,
                              OutputMode mode); // at 0x14

    virtual bool AssignWorkBuffer(void* pBuffer, u32 size); // at 0x18
    virtual void ReleaseWorkBuffer();                       // at 0x1C

    u32 GetRequiredMemSize();
    bool SetParam(const ReverbHiParam& rParam);

private:
    bool mActive;
    detail::AxfxImpl mImpl;       // at 0xC
    ReverbHiParam mParam;         // at 0x18
    AXFX_REVERBHI_EXP mAxfxParam; // at 0x30
};

} // namespace snd
} // namespace nw4r

#endif
