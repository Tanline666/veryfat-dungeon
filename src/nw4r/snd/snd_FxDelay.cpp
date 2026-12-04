#include <nw4r/snd.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {

const float FxDelay::MAX_DELAY_MIN = 0.4f;

FxDelay::FxDelay() : FxBase(), mActive(FALSE) {
    const DelayParam param;
    SetParam(param);
}

u32 FxDelay::GetRequiredMemSize() {
    u32 requiredSize = AXFXDelayExpGetMemSize(&mAxfxParam);
    return ut::RoundUp(requiredSize + detail::AxfxImpl::HEAP_SIZE_MIN, 32);
}

bool FxDelay::AssignWorkBuffer(void* pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxDelay::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxDelay::StartUp() {
    u32 requiredSize = GetRequiredMemSize();
    if (requiredSize > mImpl.GetHeapTotalSize()) {
        return FALSE;
    }

    AXFXAllocHook alloc;
    AXFXFreeHook free;
    mImpl.HookAlloc(&alloc, &free);

    BOOL result = AXFXDelayExpInit(&mAxfxParam);

    mImpl.RestoreAlloc(alloc, free);

    (void)AXFXDelayExpGetMemSize(&mAxfxParam); // debug leftover

    mActive = TRUE;
    return result;
}

void FxDelay::Shutdown() {
    if (!mActive) {
        return;
    }
    mActive = FALSE;

    AXFXAllocHook alloc;
    AXFXFreeHook free;

    mImpl.HookAlloc(&alloc, &free);
    AXFXDelayExpShutdown(&mAxfxParam);
    mImpl.RestoreAlloc(alloc, free);
}

bool FxDelay::SetParam(const DelayParam& param) {
    NW4R_ASSERT(param.maxDelay >= MAX_DELAY_MIN, 176);
    NW4R_ASSERT(param.delay >= DELAY_MIN, 177);

    mParam = param;

    float maxDelay = ut::Max(param.maxDelay, MAX_DELAY_MIN);
    bool needReAlloc = (maxDelay != mAxfxParam.maxDelay);

    mAxfxParam.maxDelay = maxDelay;
    mAxfxParam.delay = ut::Clamp(param.delay, DELAY_MIN, param.maxDelay);
    mAxfxParam.feedback = ut::Clamp(param.feedback, FEEDBACK_MIN, FEEDBACK_MAX);
    mAxfxParam.lpf = ut::Clamp(param.lpf, LPF_MIN, LPF_MAX);
    mAxfxParam.outGain = ut::Clamp(param.outGain, OUT_GAIN_MIN, OUT_GAIN_MAX);

    mAxfxParam.busIn = NULL;
    mAxfxParam.busOut = NULL;
    mAxfxParam.sendGain = 0.0f;

    if (!mActive) {
        return TRUE;
    }

    u32 memSize = GetRequiredMemSize();
    if (memSize > mImpl.GetHeapTotalSize()) {
        return FALSE;
    }

    int result;
    if (needReAlloc) {
        AXFXAllocHook alloc;
        AXFXFreeHook free;
        mImpl.HookAlloc(&alloc, &free);
        result = AXFXDelayExpSettings(&mAxfxParam);
        mImpl.RestoreAlloc(alloc, free);
    } else {
        result = AXFXDelayExpSettingsUpdate(&mAxfxParam);
    }

    return result;
}

void FxDelay::UpdateBuffer(int channels, void** buffer, u32 size,
                           SampleFormat format, f32 sampleRate,
                           OutputMode mode) {
#pragma unused(channels)
#pragma unused(size)
#pragma unused(format)
#pragma unused(sampleRate)

    if (!mActive) {
        return;
    }

    if (mode == OUTPUT_MODE_DPL2) {
        return;
    }

    AXFX_BUFFERUPDATE axfxbuf = {static_cast<s32*>(buffer[AX_STEREO_L]),
                                 static_cast<s32*>(buffer[AX_STEREO_R]),
                                 static_cast<s32*>(buffer[AX_STEREO_S])};

    AXFXDelayExpCallback(&axfxbuf, &mAxfxParam);
}

} // namespace snd
} // namespace nw4r
