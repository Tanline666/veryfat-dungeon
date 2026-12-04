#include <nw4r/snd.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {

const f32 FxChorus::DELAY_TIME_MIN = 0.1f;
const f32 FxChorus::DELAY_TIME_MAX = 50.0f;
const f32 FxChorus::DEPTH_MIN = 0.0f;
const f32 FxChorus::DEPTH_MAX = 1.0f;
const f32 FxChorus::RATE_MIN = 0.1f;
const f32 FxChorus::RATE_MAX = 2.0f;
const f32 FxChorus::FEEDBACK_MIN = 0.0f;
const f32 FxChorus::FEEDBACK_MAX = 0.99f;
const f32 FxChorus::OUT_GAIN_MIN = 0.0f;
const f32 FxChorus::OUT_GAIN_MAX = 1.0f;

FxChorus::FxChorus() : FxBase(), mActive(FALSE) {
    const ChorusParam param;
    SetParam(param);
}

u32 FxChorus::GetRequiredMemSize() {
    u32 requiredSize = AXFXChorusExpGetMemSize(&mAxfxParam);
    return ut::RoundUp(requiredSize + detail::AxfxImpl::HEAP_SIZE_MIN, 32);
}

bool FxChorus::AssignWorkBuffer(void* pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxChorus::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxChorus::StartUp() {
    u32 memSize = GetRequiredMemSize();
    if (memSize > mImpl.GetHeapTotalSize()) {
        return false;
    }

    AXFXAllocHook alloc;
    AXFXFreeHook free;
    mImpl.HookAlloc(&alloc, &free);
    int result = AXFXChorusExpInit(&mAxfxParam);
    u32 allocatedSize = mImpl.RestoreAlloc(alloc, free);

    //! Variable is debug leftover
    u32 requiredMemSize = GetRequiredMemSize();

    mActive = TRUE;
    return result;
}

void FxChorus::Shutdown() {

    if (!mActive) {
        return;
    }

    mActive = FALSE;

    AXFXAllocHook alloc;
    AXFXFreeHook free;
    mImpl.HookAlloc(&alloc, &free);

    AXFXChorusExpShutdown(&mAxfxParam);

    mImpl.RestoreAlloc(alloc, free);
}

bool FxChorus::SetParam(const ChorusParam& param) {
    NW4R_FMINMAX_ASSERT(param.delayTime, DELAY_TIME_MIN, DELAY_TIME_MAX, 177);
    NW4R_FMINMAX_ASSERT(param.depth, DEPTH_MIN, DEPTH_MAX, 178);
    NW4R_FMINMAX_ASSERT(param.rate, RATE_MIN, RATE_MAX, 179);
    NW4R_FMINMAX_ASSERT(param.feedback, FEEDBACK_MIN, FEEDBACK_MAX, 180);
    NW4R_FMINMAX_ASSERT(param.outGain, OUT_GAIN_MIN, OUT_GAIN_MAX, 181);

    mParam = param;

    mAxfxParam.delayTime =
        ut::Clamp(param.delayTime, DELAY_TIME_MIN, DELAY_TIME_MAX);
    mAxfxParam.depth = ut::Clamp(param.depth, DEPTH_MIN, DEPTH_MAX);
    mAxfxParam.rate = ut::Clamp(param.rate, RATE_MIN, RATE_MAX);
    mAxfxParam.feedback = ut::Clamp(param.feedback, FEEDBACK_MIN, FEEDBACK_MAX);
    mAxfxParam.outGain = ut::Clamp(param.outGain, OUT_GAIN_MIN, OUT_GAIN_MAX);

    mAxfxParam.busIn = NULL;
    mAxfxParam.busOut = NULL;
    mAxfxParam.sendGain = 0.0f;

    if (!mActive) {
        return TRUE;
    }

    u32 requiredSize = GetRequiredMemSize();
    if (requiredSize > mImpl.GetHeapTotalSize()) {
        return FALSE;
    }

    int result = AXFXChorusExpSettingsUpdate(&mAxfxParam);

    return result;
}

void FxChorus::UpdateBuffer(int numChannels, void* buffer[], u32 bufferSize,
                            SampleFormat format, f32 sampleRate,
                            OutputMode mode) {
#pragma unused(sampleRate)

    NW4R_ASSERT(numChannels >= 3, 246);
    NW4R_ASSERT(bufferSize == AUX_BUFFER_SIZE, 247);
    NW4R_ASSERT(format == SAMPLE_FORMAT_PCM_S32, 248);

    if (!mActive) {
        return;
    }

    if (mode == OUTPUT_MODE_DPL2) {
        return;
    }

    (void)numChannels;
    (void)bufferSize;
    (void)format;

    AXFX_BUFFERUPDATE axfxbuf = {static_cast<s32*>(buffer[0]),
                                 static_cast<s32*>(buffer[1]),
                                 static_cast<s32*>(buffer[2])};

    AXFXChorusExpCallback(&axfxbuf, &mAxfxParam);
}

} // namespace snd
} // namespace nw4r
