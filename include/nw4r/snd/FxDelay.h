#ifndef NW4R_SND_FX_DELAY_H
#define NW4R_SND_FX_DELAY_H
#include <nw4r/types_nw4r.h>

#include <nw4r/snd/AxfxImpl.h>
#include <nw4r/snd/FxBase.h>

#include <revolution/AXFX.h>

namespace nw4r {
namespace snd {
namespace detail {
struct FxDelayParam {
    f32 delay;    // at 0x0
    f32 feedback; // at 0x4
    f32 outGain;  // at 0x8
    f32 maxDelay;
    f32 lpf;

    FxDelayParam()
        : delay(160.0f),
          feedback(0.4f),
          outGain(1.0f),
          maxDelay(160.0f),
          lpf(1.0f) {}
};
} // namespace detail

class FxDelay : public FxBase {
public:
    typedef detail::FxDelayParam DelayParam;

    static const float MAX_DELAY_MIN;
    static const float DELAY_MIN;
    static const float FEEDBACK_MIN;
    static const float FEEDBACK_MAX;
    static const float LPF_MIN;
    static const float LPF_MAX;
    static const float OUT_GAIN_MIN;
    static const float OUT_GAIN_MAX;

public:
    FxDelay();

    virtual ~FxDelay() {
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
    bool SetParam(const DelayParam& rParam);

private:
    bool mActive;
    detail::AxfxImpl mImpl;    // at 0xC
    DelayParam mParam;         // at 0x18
    AXFX_DELAY_EXP mAxfxParam; // at 0x24
};

} // namespace snd
} // namespace nw4r

#endif
