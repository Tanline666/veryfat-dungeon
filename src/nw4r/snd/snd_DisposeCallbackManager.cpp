#include <nw4r/snd.h>

namespace nw4r {
namespace snd {
namespace detail {

DisposeCallbackManager& DisposeCallbackManager::GetInstance() {
    ut::AutoInterruptLock lock;
    static DisposeCallbackManager instance;
    return instance;
}

DisposeCallbackManager::DisposeCallbackManager() {}

void DisposeCallbackManager::RegisterDisposeCallback(
    DisposeCallback* pCallback) {
    mCallbackList.PushBack(pCallback);
}

void DisposeCallbackManager::UnregisterDisposeCallback(
    DisposeCallback* pCallback) {
    mCallbackList.Erase(pCallback);
}

void DisposeCallbackManager::Dispose(void* mem, u32 size, void* pArg) {
#pragma unused(pArg)

    const void* start = mem;
    const void* end = static_cast<u8*>(mem) + size;

    SoundThread::AutoLock lock;

    for (DisposeCallbackList::Iterator itr =
             GetInstance().mCallbackList.GetBeginIter();
         itr != GetInstance().mCallbackList.GetEndIter();) {
        DisposeCallbackList::Iterator curItr = itr++;
        curItr->InvalidateData(start, end);
    }
}

void DisposeCallbackManager::DisposeWave(void* mem, u32 size, void* pArg) {
#pragma unused(pArg)

    const void* start = mem;
    const void* end = static_cast<u8*>(mem) + size;

    SoundThread::AutoLock lock;

    for (DisposeCallbackList::Iterator itr =
             GetInstance().mCallbackList.GetBeginIter();
         itr != GetInstance().mCallbackList.GetEndIter();) {
        DisposeCallbackList::Iterator curItr = itr++;
        curItr->InvalidateWaveData(start, end);
    }
}

} // namespace detail
} // namespace snd
} // namespace nw4r
