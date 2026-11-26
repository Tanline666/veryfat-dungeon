#include <nw4r/snd.h>

namespace nw4r {
namespace snd {
namespace detail {

PlayerHeap::PlayerHeap()
    : mSound(NULL),
      mPlayer(NULL),
      mStartAddress(NULL),
      mEndAddress(NULL),
      mAllocAddress(NULL) {}

PlayerHeap::~PlayerHeap() {
    Destroy();
}

bool PlayerHeap::Create(void* startAddress, u32 size) {
    void* endAddress = ut::AddOffsetToPtr(startAddress, size);
    startAddress = ut::RoundUp(startAddress, 32);
    if (startAddress > endAddress)
        return FALSE;

    mStartAddress = startAddress;
    mEndAddress = endAddress;
    mAllocAddress = mStartAddress;

    return TRUE;
}

void PlayerHeap::Destroy() {
    Clear();
    mAllocAddress = NULL;
}

void* PlayerHeap::Alloc(u32 size) {
    NW4R_ALIGN_ASSERT(mAllocAddress, 32, 108);

    void* endp = ut::AddOffsetToPtr(mAllocAddress, size);
    if (endp > mEndAddress)
        return NULL;

    void* allocAddress = mAllocAddress;
    mAllocAddress = ut::RoundUp(endp, 32);
    return allocAddress;
}

void PlayerHeap::Clear() {
    detail::SoundThread::AutoLock lockForDispose;

    detail::DisposeCallbackManager::GetInstance().Dispose(
        mStartAddress, ut::GetOffsetFromPtr(mStartAddress, mAllocAddress),
        NULL);
    detail::DisposeCallbackManager::GetInstance().DisposeWave(
        mStartAddress, ut::GetOffsetFromPtr(mStartAddress, mAllocAddress),
        NULL);

    mAllocAddress = mStartAddress;
}

u32 PlayerHeap::GetFreeSize() const {
    s32 offset = ut::GetOffsetFromPtr(mAllocAddress, mEndAddress);
    NW4R_ASSERT(offset >= 0, 157);
    return offset;
}

void PlayerHeap::AttachSound(BasicSound* sound) {
    NW4R_NULL_ASSERT(sound, 172);
    NW4R_ASSERT(mSound == NULL, 173);

    mSound = sound;
}

void PlayerHeap::DetachSound(BasicSound* sound) {
#pragma unused(sound)

    NW4R_NULL_ASSERT(sound, 189);
    NW4R_ASSERT(sound == mSound, 189);

    mSound = NULL;
}

} // namespace detail
} // namespace snd
} // namespace nw4r
