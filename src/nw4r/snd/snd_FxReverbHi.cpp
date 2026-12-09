#include <nw4r/snd.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {

const float FxReverbHi::PRE_DELAY_TIME_MAX_MIN = 0.0f;
const float FxReverbHi::PRE_DELAY_TIME_MIN = 0.0f;
const float FxReverbHi::FUSED_TIME_MIN = 0.0f;
const float FxReverbHi::COLORATION_MIN = 0.0f;
const float FxReverbHi::COLORATION_MAX = 1.0f;
const float FxReverbHi::DAMPING_MIN = 0.0f;
const float FxReverbHi::DAMPING_MAX = 1.0f;
const float FxReverbHi::CROSSTALK_MIN = 0.0f;
const float FxReverbHi::CROSSTALK_MAX = 1.0f;
const float FxReverbHi::EARLY_GAIN_MIN = 0.0f;
const float FxReverbHi::EARLY_GAIN_MAX = 1.0f;
const float FxReverbHi::FUSED_GAIN_MIN = 0.0f;
const float FxReverbHi::FUSED_GAIN_MAX = 1.0f;
const float FxReverbHi::OUT_GAIN_MIN = 0.0f;
const float FxReverbHi::OUT_GAIN_MAX = 1.0f;

FxReverbHi::FxReverbHi() : FxBase(), mActive(FALSE) {
    const ReverbHiParam param;
    SetParam(param);
}

u32 FxReverbHi::GetRequiredMemSize() {
    u32 memSize = AXFXReverbHiExpGetMemSize(&mAxfxParam);
    return ut::RoundUp(memSize + detail::AxfxImpl::HEAP_SIZE_MIN, 32);
}

bool FxReverbHi::AssignWorkBuffer(void* pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxReverbHi::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxReverbHi::StartUp() {
    u32 memSize = GetRequiredMemSize();
    if (memSize > mImpl.GetHeapTotalSize()) {
        return false;
    }

    AXFXAllocHook alloc;
    AXFXFreeHook free;
    mImpl.HookAlloc(&alloc, &free);
    BOOL success = AXFXReverbHiExpInit(&mAxfxParam);

    u32 allocatedSize = mImpl.RestoreAlloc(alloc, free);
    u32 rquiredMemSize = GetRequiredMemSize();
    // clang-format off
    NW4R_WARNING(
        ut::RoundUp(sizeof(MEMiHeapHead) + sizeof(MEMiFrmHeapHead) +
                        allocatedSize + 32, 32) == requiredMemSize,
        138, "differ between allocated buffer size(%d) and required mem size(%d).",
        ut::RoundUp(sizeof(MEMiHeapHead) + sizeof(MEMiFrmHeapHead) +
                        allocatedSize + 32, 32), requiredMemSize);
    // clang-format on

    mActive = TRUE;
    return success;
}

void FxReverbHi::Shutdown() {
    if (!mActive) {
        return;
    }
    mActive = FALSE;

    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mImpl.HookAlloc(&allocHook, &freeHook);

    AXFXReverbHiExpShutdown(&mAxfxParam);

    mImpl.RestoreAlloc(allocHook, freeHook);
}

bool FxReverbHi::SetParam(const ReverbHiParam& param) {
    mParam = param;

    f32 preDelayTimeMax =
        ut::Max(param.preDelayTimeMax, PRE_DELAY_TIME_MAX_MIN);
    bool needReAlloc = (preDelayTimeMax != mAxfxParam.preDelayTimeMax);

    mAxfxParam.earlyMode = param.earlyMode;
    mAxfxParam.preDelayTimeMax = preDelayTimeMax;
    mAxfxParam.preDelayTime = ut::Clamp(param.preDelayTime, PRE_DELAY_TIME_MIN,
                                        param.preDelayTimeMax);
    mAxfxParam.fusedMode = param.fusedMode;
    mAxfxParam.fusedTime = ut::Max(param.fusedTime, FUSED_TIME_MIN);
    mAxfxParam.coloration =
        ut::Clamp(param.coloration, COLORATION_MIN, COLORATION_MAX);
    mAxfxParam.damping = ut::Clamp(param.damping, DAMPING_MIN, DAMPING_MAX);
    mAxfxParam.crosstalk =
        ut::Clamp(param.crosstalk, CROSSTALK_MIN, CROSSTALK_MAX);
    mAxfxParam.earlyGain =
        ut::Clamp(param.earlyGain, EARLY_GAIN_MIN, EARLY_GAIN_MAX);
    mAxfxParam.fusedGain =
        ut::Clamp(param.fusedGain, FUSED_GAIN_MIN, FUSED_GAIN_MAX);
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

    BOOL result;
    if (needReAlloc) {
        AXFXAllocHook allocHook;
        AXFXFreeHook freeHook;
        mImpl.HookAlloc(&allocHook, &freeHook);

        result = AXFXReverbHiExpSettings(&mAxfxParam);

        mImpl.RestoreAlloc(allocHook, freeHook);
    } else {
        result = AXFXReverbHiExpSettingsUpdate(&mAxfxParam);
    }

    return result;
}

void FxReverbHi::UpdateBuffer(int numChannels, void* buffer[], u32 bufferSize,
                              SampleFormat format, f32 sampleRate,
                              OutputMode mode) {
#pragma unused(numChannels)
#pragma unused(bufferSize)
#pragma unused(format)
#pragma unused(sampleRate)

    if (!mActive) {
        return;
    }

    if (mode == OUTPUT_MODE_DPL2) {
        return;
    }

    NW4R_ASSERT(numChannels >= 3, 262);
    NW4R_ASSERT(bufferSize == AUX_BUFFER_SIZE, 263);
    NW4R_ASSERT(format == SAMPLE_FORMAT_PCM_S32, 264);

    AXFX_BUFFERUPDATE axfxbuf = {static_cast<s32*>(buffer[AX_STEREO_L]),
                                 static_cast<s32*>(buffer[AX_STEREO_R]),
                                 static_cast<s32*>(buffer[AX_STEREO_S])};

    AXFXReverbHiExpCallback(&axfxbuf, &mAxfxParam);
}

} // namespace snd
} // namespace nw4r
