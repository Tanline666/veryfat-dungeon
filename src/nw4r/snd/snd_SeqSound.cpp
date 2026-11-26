#include <nw4r/snd.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {
namespace detail {

NW4R_UT_RTTI_DEF_DERIVED(SeqSound, BasicSound);

SeqSound::SeqSound(SoundInstanceManager<SeqSound>* manager, int priority,
                   int ambientPriority)
    : BasicSound(priority, ambientPriority),
      mTempSpecialHandle(NULL),
      mManager(manager),
      mFileStream(NULL),
      mLoadingFlag(FALSE),
      mPreparedFlag(FALSE),
      mStartOffset(0) {}

void SeqSound::InitParam() {
    BasicSound::InitParam();
    mStartOffset = 0;
}

SeqPlayer::SetupResult SeqSound::Setup(SeqTrackAllocator* trackAllocator,
                                       u32 allocTracks,
                                       NoteOnCallback* callback) {
    NW4R_NULL_ASSERT(callback, 95);

    InitParam();
    return mSeqPlayer.Setup(trackAllocator, allocTracks, GetVoiceOutCount(),
                            callback);
}

void SeqSound::Prepare(const void* seqBase, s32 seqOffset,
                       SeqPlayer::OffsetType startType, int startOffset) {
    NW4R_NULL_ASSERT(seqBase, 124);

    mSeqPlayer.SetSeqData(seqBase, seqOffset);
    Skip(startType, startOffset);

    mPreparedFlag = true;
}

void SeqSound::Prepare(ut::FileStream* pStream, s32 seqOffset,
                       SeqPlayer::OffsetType startType, int startOffset) {
    mFileStream = pStream;
    mSeqOffset = seqOffset;
    mStartOffsetType = startType;
    mStartOffset = startOffset;

    if (!LoadData(NotifyLoadAsyncEndSeqData, this)) {
        Shutdown();
    }
}

void SeqSound::NotifyLoadAsyncEndSeqData(bool success, const void* pBase,
                                         void* pCallbackArg) {
    SeqSound* p = static_cast<SeqSound*>(pCallbackArg);

    p->mLoadingFlag = false;

    if (!success) {
        p->Stop(0);
    } else {
        p->mSeqPlayer.SetSeqData(pBase, p->mSeqOffset);

        if (p->mStartOffset > 0) {
            p->mSeqPlayer.Skip(p->mStartOffsetType, p->mStartOffset);
        }

        p->mPreparedFlag = true;
    }
}

void SeqSound::Skip(SeqPlayer::OffsetType offsetType, int offset) {
    if (offset > 0) {
        mSeqPlayer.Skip(offsetType, offset);
    }
}

void SeqSound::Shutdown() {
    if (mLoadingFlag) {
        TaskManager::GetInstance().CancelTask(&mSeqLoadTask);
    }

    if (mFileStream) {
        mFileStream->Close();
        mFileStream = NULL;
    }

    BasicSound::Shutdown();
    mManager->Free(this);
}

void SeqSound::SetTempoRatio(f32 tempo) {
    mSeqPlayer.SetTempoRatio(tempo);
}

void SeqSound::SetChannelPriority(int priority) {
    mSeqPlayer.SetChannelPriority(priority);
}

void SeqSound::SetReleasePriorityFix(bool flag) {
    mSeqPlayer.SetReleasePriorityFix(flag);
}

void SeqSound::SetSeqUserprocCallback(SeqUserprocCallback callback, void* arg) {
    mSeqPlayer.SetSeqUserprocCallback(callback, arg);
}

void SeqSound::OnUpdatePlayerPriority() {
    mManager->UpdatePriority(this, CalcCurrentPlayerPriority());
}

void SeqSound::SetTrackMute(u32 trackBitFlag, SeqMute mute) {
    mSeqPlayer.SetTrackMute(trackBitFlag, mute);
}

void SeqSound::SetTrackVolume(u32 trackFlags, f32 volume) {
    mSeqPlayer.SetTrackVolume(trackFlags, volume);
}

void SeqSound::SetTrackPitch(u32 trackFlags, f32 pitch) {
    mSeqPlayer.SetTrackPitch(trackFlags, pitch);
}

bool SeqSound::ReadVariable(int varNo, s16* var) const {
    if (!IsStarted()) {
        *var = SeqPlayer::VARIABLE_DEFAULT_VALUE;
    } else {
        *var = mSeqPlayer.GetLocalVariable(varNo);
    }

    return TRUE;
}

bool SeqSound::WriteVariable(int idx, s16 value) {
    mSeqPlayer.SetLocalVariable(idx, value);
    return true;
}

bool SeqSound::WriteGlobalVariable(int idx, s16 value) {
    SeqPlayer::SetGlobalVariable(idx, value);
    return true;
}

u32 SeqSound::GetTick() const {
    if (!IsStarted()) {
        return NULL;
    }

    return mSeqPlayer.GetTickCounter();
}

bool SeqSound::IsAttachedTempSpecialHandle() {
    return mTempSpecialHandle != NULL;
}

void SeqSound::DetachTempSpecialHandle() {
    mTempSpecialHandle->DetachSound();
}

bool SeqSound::LoadData(SeqLoadCallback pCalllback, void* pCallbackArg) {
    mLoadingFlag = true;

    PlayerHeap* pHeap = static_cast<BasicSound*>(pCallbackArg)->GetPlayerHeap();
    if (pHeap == NULL) {
        return false;
    }

    u32 size = mFileStream->GetSize();
    void* pData = pHeap->Alloc(size);

    if (pData == NULL) {
        return false;
    }

    mSeqLoadTask.mFileStream = mFileStream;
    mSeqLoadTask.mBuffer = pData;
    mSeqLoadTask.mBufferSize = size;
    mSeqLoadTask.callback = pCalllback;
    mSeqLoadTask.callbackData = this;

    TaskManager::GetInstance().AppendTask(&mSeqLoadTask);
    return true;
}

SeqSound::SeqLoadTask::SeqLoadTask()
    : mFileStream(NULL), mBuffer(NULL), callback(NULL), callbackData(NULL) {}

void SeqSound::SeqLoadTask::Execute() {
    mFileStream->Seek(0, ut::FileStream::SEEK_ORIGIN_BEG);

    s32 bytesRead = mFileStream->Read(mBuffer, mBufferSize);
    mFileStream = NULL;

    if (bytesRead == DVD_RESULT_CANCELED) {
        if (callback != NULL) {
            callback(false, NULL, callbackData);
        }
    } else if (bytesRead != mBufferSize) {
        if (callback != NULL) {
            callback(false, NULL, callbackData);
        }
    } else {
        SeqFileReader reader(mBuffer);
        const void* pBase = reader.GetBaseAddress();

        if (callback != NULL) {
            callback(true, pBase, callbackData);
        }
    }
}

void SeqSound::SeqLoadTask::Cancel() {
    if (callback != NULL) {
        callback(false, NULL, callbackData);
    }
}

void SeqSound::SeqLoadTask::OnCancel() {
    callback = NULL;

    if (mFileStream != NULL) {
        mFileStream->Cancel();
    }
}

} // namespace detail
} // namespace snd
} // namespace nw4r
