#include <nw4r/snd.h>
#include <nw4r/ut.h>

#include <climits>
#include <cstring>

namespace nw4r {
namespace snd {
namespace detail {

u8 StrmPlayer::sLoadBuffer[LOAD_BUFFER_SIZE] ALIGN(32);
OSMutex StrmPlayer::sLoadBufferMutex;

bool StrmPlayer::sStaticInitFlag = FALSE;

StrmPlayer::StrmPlayer()
    : mSetupFlag(FALSE), mActiveFlag(FALSE), mFileStream(NULL) {

    if (!sStaticInitFlag) {
        OSInitMutex(&sLoadBufferMutex);
        sStaticInitFlag = TRUE;
    }

    u32 taskCount = mStrmDataLoadTaskPool.Create(mStrmDataLoadTaskArea,
                                                 sizeof(mStrmDataLoadTaskArea));
    NW4R_ASSERT(taskCount == BUFFER_BLOCK_COUNT_MAX, 70);
}

StrmPlayer::~StrmPlayer() {
    Shutdown();
}

StrmPlayer::SetupResult StrmPlayer::Setup(StrmBufferPool* bufferPool,
                                          int allocChannelCount,
                                          u16 allocTrackFlag,
                                          int voiceOutCount) {
    SoundThread::AutoLock lock;

    if (mSetupFlag) {
        Shutdown();
    }

    InitParam();

    mChannelCount = ut::Min(allocChannelCount, STRM_CHANNEL_NUM);

    u32 bitMask = allocTrackFlag;
    int trackIndex = 0;
    while (bitMask != 0) {
        if (bitMask & 1) {
            if (trackIndex >= STRM_TRACK_NUM) {
                break;
            }
            mTracks[trackIndex].mActiveFlag = TRUE;
        }
        bitMask >>= 1;
        trackIndex++;
    }
    mTrackCount = ut::Min(trackIndex, STRM_TRACK_NUM);
    if (mTrackCount == NULL) {
        return SETUP_ERR_UNKNOWN;
    }

    mVoiceOutCount = voiceOutCount;
    mBufferPool = bufferPool;

    {
        ut::AutoInterruptLock lockIntr;

        if (mChannelCount > 0) {
            if (!AllocStrmBuffers()) {
                return SETUP_ERR_CANNOT_ALLOCATE_BUFFER;
            }
            mAllocStrmBufferFlag = true;
        }
    }

    mSetupFlag = TRUE;

    return SETUP_SUCCESS;
}

void StrmPlayer::Shutdown() {
    Stop();

    SoundThread::AutoLock lock;

    if (!mSetupFlag) {
        return;
    }

    mBufferPool = NULL;
    mStrmDataLoadTaskPool.Destroy(
        mStrmDataLoadTaskArea, DATA_BLOCK_COUNT_MAX * sizeof(StrmDataLoadTask));

    mSetupFlag = FALSE;
}

bool StrmPlayer::Prepare(ut::FileStream* pFileStream,
                         StartOffsetType offsetType, int offset) {
    SoundThread::AutoLock lock;

    mFileStream = pFileStream;
    mStartOffsetType = offsetType;
    mStartOffset = offset;

    mTaskErrorFlag = FALSE;
    mTaskCancelFlag = FALSE;
    mLoadingDelayFlag = FALSE;
    mActiveFlag = TRUE;
    SoundThread::GetInstance().RegisterPlayerCallback(this);

    StrmHeaderLoadTask* pTask = &mStrmHeaderLoadTask;
    pTask->player = this;
    pTask->fileStream = mFileStream;
    pTask->startOffsetType = mStartOffsetType;
    pTask->startOffset = mStartOffset;
    TaskManager::GetInstance().AppendTask(pTask);

    return TRUE;
}

bool StrmPlayer::Start() {
    SoundThread::AutoLock lock;

    if (!mPreparedFlag) {
        return FALSE;
    }

    if (!mStartedFlag) {
        if (!AllocVoices(mVoiceOutCount)) {
            FreeStrmBuffers();
            return FALSE;
        }

        s32 blockIndex = 0;
        u32 blockOffset = 0;
        s32 loopCount = 0;

        if (!CalcStartOffset(&blockIndex, &blockOffset, &loopCount)) {
            NW4R_ASSERT(false, 276);
            return FALSE;
        }

        mLoopCounter += loopCount;

        const u32 sampleBufferLen = mDataBlockSize * mPlayingBufferBlockCount;
        const u32 sampleCount =
            GetSampleByByte(sampleBufferLen, mStrmInfo.sampleFormat);

        for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {
            StrmTrack& track = mTracks[trackIndex];
            if (!track.mActiveFlag)
                continue;

            WaveInfo waveData;
            waveData.sampleFormat = mStrmInfo.sampleFormat;
            waveData.loopFlag = TRUE;
            waveData.numChannels = track.mTrackInfo.channelCount;
            waveData.sampleRate = mStrmInfo.sampleRate;
            waveData.loopStart = 0;
            waveData.loopEnd = sampleCount;

            for (int channelIndex = 0;
                 channelIndex < track.mTrackInfo.channelCount; channelIndex++) {
                StrmChannel* channel = GetTrackChannel(track, channelIndex);
                if (channel == NULL)
                    continue;

                WaveInfo::ChannelParam& channelParam =
                    waveData.channelParam[channelIndex];

                channelParam.dataAddr = channel->bufferAddress;
                channelParam.adpcmParam = channel->adpcmParam;
                channelParam.adpcmLoopParam = channel->adpcmLoopParam;

                channelParam.adpcmParam.pred_scale =
                    *reinterpret_cast<u8*>(channel->bufferAddress);
            }

            ut::AutoInterruptLock lock;
            if (track.mVoice != NULL) {
                track.mVoice->Setup(waveData, blockOffset);
                track.mVoice->SetVoiceType(AxVoice::VOICE_TYPE_STREAM);
                track.mVoice->Start();
            }
        }
        if (blockIndex == mStrmInfo.numBlocks - 2) {
            UpdateDataLoopAddress(1);
        } else if (blockIndex == mStrmInfo.numBlocks - 1) {
            UpdateDataLoopAddress(0);
        }

        UpdatePauseStatus();

        mStartedFlag = TRUE;
    }

    return TRUE;
}

u32 StrmPlayer::GetSampleByByte(u32 byte, SampleFormat format) {
    u32 samples = 0;
    u32 frac;

    switch (format) {
    case SAMPLE_FORMAT_DSP_ADPCM:
        samples = (byte / 8) * 14;
        frac = (byte % 8);
        if (frac) {
            samples += (frac - 1) * 2;
        }
        break;
    case SAMPLE_FORMAT_PCM_S8:
        samples = byte;
        break;
    case SAMPLE_FORMAT_PCM_S16:
        samples = byte >> 1;
        break;
    default:
        NW4R_ASSERTMSG(false, 368, "Invalid format\n");
        break;
    }

    return samples;
}

void StrmPlayer::Stop() {
    {
        SoundThread::AutoLock lock;

        for (int trackIndex = 0; trackIndex < STRM_TRACK_NUM; trackIndex++) {
            if (!mTracks[trackIndex].mActiveFlag)
                continue;
            Voice* voice = mTracks[trackIndex].mVoice;
            if (voice != NULL) {
                voice->Stop();
            }
        }

        if (mActiveFlag) {
            SoundThread::GetInstance().UnregisterPlayerCallback(this);
        }
    }

    TaskManager::GetInstance().CancelTask(&mStrmHeaderLoadTask);

    {
        ut::AutoInterruptLock lock;
        while (!mStrmDataLoadTaskList.IsEmpty()) {
            StrmDataLoadTask* task = &mStrmDataLoadTaskList.GetBack();
            TaskManager::GetInstance().CancelTask(task);
        }
    }

    FreeStrmBuffers();
    FreeVoices();

    {
        SoundThread::AutoLock lock;

        if (mFileStream != NULL) {
            mFileStream->Close();
            mFileStream = NULL;
        }
    }

    mStartedFlag = FALSE;
    mPreparedFlag = FALSE;
    mActiveFlag = FALSE;
}

void StrmPlayer::Pause(bool flag) {
    SoundThread::AutoLock lock;

    mPauseFlag = flag;

    if (flag) {
        mLoadWaitFlag = TRUE;
    }

    UpdatePauseStatus();
}

DECOMP_FORCELITERAL(snd_StrmPlayer_cpp, 0.0f);
DECOMP_FORCELITERAL(snd_StrmPlayer_cpp, 4503601774854144.0);
DECOMP_FORCELITERAL(snd_StrmPlayer_cpp, 4503599627370496.0);

void StrmPlayer::InitParam() {
    BasicPlayer::InitParam();

    mStartedFlag = FALSE;
    mPreparedFlag = FALSE;
    mLoadFinishFlag = FALSE;

    mPauseFlag = FALSE;
    mPauseStatus = FALSE;

    mLoadWaitFlag = FALSE;
    mNoRealtimeLoadFlag = FALSE;

    mPlayFinishFlag = FALSE;

    mSkipUpdateAdpcmLoop = FALSE;
    mValidAdpcmLoop = FALSE;

    mAllocStrmBufferFlag = FALSE;

    mLoopCounter = 0;
    mVoiceOutCount = 1;
    mLoadWaitCount = 0;

    for (int trackIndex = 0; trackIndex < STRM_TRACK_NUM; trackIndex++) {
        StrmTrack& track = mTracks[trackIndex];
        track.mActiveFlag = FALSE;
        track.mVolume = 1.0f;
        track.mPan = 0.0f;
        track.mVoice = NULL;
    }

    for (int channelIndex = 0; channelIndex < STRM_CHANNEL_NUM;
         channelIndex++) {
        StrmChannel& channel = mChannels[channelIndex];
        channel.bufferAddress = NULL;
    }
}

bool StrmPlayer::LoadHeader(ut::FileStream* fileStream,
                            StartOffsetType startOffsetType, int startOffset) {
    ut::detail::AutoLock<OSMutex> lock(sLoadBufferMutex);

    StrmFileLoader loader(*fileStream);
    if (!loader.LoadFileHeader(sLoadBuffer, LOAD_BUFFER_SIZE)) {
        return FALSE;
    }

    if (!loader.ReadStrmInfo(&mStrmInfo)) {
        return FALSE;
    }

    if (mChannelCount == 0) {
        mChannelCount = ut::Min(loader.GetChannelCount(), STRM_CHANNEL_NUM);
    }

    for (int i = 0; i < mTrackCount; i++) {
        if (!loader.ReadStrmTrackInfo(&mTracks[i].mTrackInfo, i)) {
            return FALSE;
        }
    }

    if (IsAdpcm()) {
        for (int i = 0; i < mChannelCount; i++) {
            if (!loader.ReadAdpcmInfo(&mChannels[i].adpcmParam,
                                      &mChannels[i].adpcmLoopParam, i)) {
                return FALSE;
            }
        }

        if (startOffset != 0) {
            int startOffsetSamples;
            if (startOffsetType ==
                detail::StrmPlayer::START_OFFSET_TYPE_SAMPLE) {
                startOffsetSamples = startOffset;
            } else if (startOffsetType ==
                       detail::StrmPlayer::START_OFFSET_TYPE_MILLISEC) {
                startOffsetSamples = startOffset * mStrmInfo.sampleRate / 1000;
            }

            s32 blockIndex =
                startOffsetSamples / static_cast<s32>(mStrmInfo.blockSamples);
            u16 yn1[STRM_CHANNEL_NUM];
            u16 yn2[STRM_CHANNEL_NUM];
            if (!loader.ReadAdpcBlockData(yn1, yn2, blockIndex,
                                          mStrmInfo.numChannels)) {
                return FALSE;
            }
            for (int i = 0; i < mStrmInfo.numChannels; i++) {
                mChannels[i].adpcmParam.yn1 = yn1[i];
                mChannels[i].adpcmParam.yn2 = yn2[i];
            }
        }
    }

    if (!SetupPlayer()) {
        return FALSE;
    }

    mPrepareCounter = 0;
    for (int i = 0; i < mBufferBlockCountBase; i++) {
        UpdateLoadingBlockIndex();
        mPrepareCounter++;

        if (mLoadFinishFlag) {
            break;
        }
    }

    if (mStrmInfo.numBlocks <= 2 && !mStrmInfo.loopFlag) {
        SetLoopEndToZeroBuffer(mStrmInfo.numBlocks - 1);
    }

    return TRUE;
}

bool StrmPlayer::LoadStreamData(ut::FileStream* fileStream, int offset,
                                u32 size, u32 blockSize, int bufferBlockIndex,
                                bool needUpdateAdpcmLoop) {
#pragma unused(size)

    ut::DvdFileStream* dvdStream =
        ut::DynamicCast<ut::DvdFileStream*>(fileStream);

    if (dvdStream != NULL) {
        dvdStream->SetPriority(DVD_PRIO_HIGH);
    }

    ut::detail::AutoLock<OSMutex> lock(sLoadBufferMutex);
    DCInvalidateRange(sLoadBuffer, sizeof(sLoadBuffer));

    int loadOffset = offset + mStrmInfo.blockHeaderOffset;
    u16 adpcmPredScale[STRM_CHANNEL_NUM];

    int currentChannel = 0;
    while (currentChannel < mChannelCount) {

        int loadChannelCount = LOAD_BUFFER_CHANNEL_NUM;

        if (currentChannel + loadChannelCount > mChannelCount) {
            loadChannelCount = mChannelCount - currentChannel;
        }

        u32 loadSize = blockSize * loadChannelCount;

        fileStream->Seek(loadOffset, ut::FileStream::SEEK_ORIGIN_BEG);
        s32 resultSize = fileStream->Read(sLoadBuffer, loadSize);
        if (resultSize != loadSize) {
            return FALSE;
        }

        for (int i = 0; i < loadChannelCount; i++) {
            if (needUpdateAdpcmLoop) {
                adpcmPredScale[currentChannel] = sLoadBuffer[blockSize * i];
            }

            u32 len = blockSize;
            const void* source = ut::AddOffsetToPtr(sLoadBuffer, blockSize * i);

            void* dest =
                ut::AddOffsetToPtr(mChannels[currentChannel].bufferAddress,
                                   mDataBlockSize * bufferBlockIndex);

            std::memcpy(dest, source, len);
            DCFlushRange(dest, len);

            ++currentChannel;
        }

        loadOffset += loadSize;
    }

    if (needUpdateAdpcmLoop) {
        SetAdpcmLoopContext(mChannelCount, adpcmPredScale);
    }

    if (!mPreparedFlag && --mPrepareCounter == 0) {
        mPreparedFlag = TRUE;
    }

    return TRUE;
}

bool StrmPlayer::SetupPlayer() {
    u32 poolBlockSize = mBufferPool->GetBlockSize();

    s32 blockIndex = 0;
    u32 blockOffset = 0;
    s32 loopCount = 0;
    if (!CalcStartOffset(&blockIndex, &blockOffset, &loopCount)) {
        return FALSE;
    }

    mLoopStartBlockIndex = mStrmInfo.loopStart / mStrmInfo.blockSamples;
    mLastBlockIndex = mStrmInfo.numBlocks - 1;

    mDataBlockSize = mStrmInfo.blockSize;
    if (mDataBlockSize > DATA_BLOCK_SIZE_MAX) {
        return FALSE;
    }

    mBufferBlockCount = poolBlockSize / mDataBlockSize;
    if (mBufferBlockCount < DATA_BLOCK_COUNT_MIN) {
        return FALSE;
    } else if (mBufferBlockCount > DATA_BLOCK_COUNT_MAX) {
        mBufferBlockCount = DATA_BLOCK_COUNT_MAX;
    }

    mBufferBlockCountBase = mBufferBlockCount - 1;
    mChangeNumBlocks = mBufferBlockCountBase;

    mPlayingDataBlockIndex = blockIndex;
    mLoadingDataBlockIndex = blockIndex;

    mLoadingBufferBlockIndex = 0;
    mPlayingBufferBlockIndex = 0;

    if (mNoRealtimeLoadFlag) {
        mLoadingBufferBlockCount = mStrmInfo.numBlocks;
    } else {
        mLoadingBufferBlockCount = CalcLoadingBufferBlockCount();
    }

    mPlayingBufferBlockCount = mLoadingBufferBlockCount;

    {
        ut::AutoInterruptLock lock;

        if (!mAllocStrmBufferFlag) {
            if (!AllocStrmBuffers()) {
                return false;
            }
            mAllocStrmBufferFlag = true;
        }
    }

    return TRUE;
}

bool StrmPlayer::AllocStrmBuffers() {
    for (int index = 0; index < mChannelCount; index++) {
        void* strmBuffer = mBufferPool->Alloc();
        if (strmBuffer == NULL) {
            for (int i = 0; i < index; i++) {
                mBufferPool->Free(mChannels[i].bufferAddress);
                mChannels[i].bufferAddress = NULL;
            }
            return FALSE;
        }

        mChannels[index].bufferAddress = strmBuffer;
    }
    return TRUE;
}

void StrmPlayer::FreeStrmBuffers() {
    for (int index = 0; index < mChannelCount; index++) {
        if (mChannels[index].bufferAddress == NULL) {
            continue;
        }
        mBufferPool->Free(mChannels[index].bufferAddress);
        mChannels[index].bufferAddress = NULL;
    }
}

bool StrmPlayer::AllocVoices(int voiceOutCount) {
    ut::AutoInterruptLock lock;

    NW4R_NULL_ASSERT(mBufferPool, 992);

    for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {
        StrmTrack& track = mTracks[trackIndex];

        if (!track.mActiveFlag) {
            continue;
        }

        Voice* voice = VoiceManager::GetInstance().AllocVoice(
            track.mTrackInfo.channelCount, voiceOutCount,
            Voice::PRIORITY_NODROP, VoiceCallbackFunc, &track);
        if (voice == NULL) {
            for (int i = 0; i < trackIndex; i++) {
                StrmTrack& t = mTracks[i];
                if (t.mVoice != NULL) {
                    t.mVoice->Free();
                    t.mVoice = NULL;
                }
            }
            return FALSE;
        }

        track.mVoice = voice;
        track.mVoice->SetVoiceOutParamPitchDisableFlag(TRUE);
    }

    return TRUE;
}

void StrmPlayer::FreeVoices() {
    ut::AutoInterruptLock lock;

    for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {
        StrmTrack& track = mTracks[trackIndex];
        if (!track.mActiveFlag) {
            continue;
        }

        if (track.mVoice != NULL) {
            track.mVoice->Free();
            track.mVoice = NULL;
        }
    }
}

void StrmPlayer::Update() {
    if (!mActiveFlag) {
        return;
    }

    if (mTaskErrorFlag && !mTaskCancelFlag) {
        NW4R_WARNING(FALSE, 1076, "Task error is occured.");
        Stop();
        return;
    }

    if (mStartedFlag) {
        for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {
            StrmTrack& track = mTracks[trackIndex];
            if (!track.mActiveFlag)
                continue;
            if (track.mVoice == NULL) {
                Stop();
                return;
            }
        }
    }

    if (mLoadWaitFlag) {
        if (mStrmDataLoadTaskList.IsEmpty() && (!CheckDiskDriveError())) {
            mLoadWaitFlag = FALSE;
            UpdatePauseStatus();
        }
    }

    if (mLoadingDelayFlag) {
        mLoadingDelayFlag = FALSE;
    }

    for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {
        UpdateVoiceParams(&mTracks[trackIndex]);
    }
}

void StrmPlayer::UpdateVoiceParams(StrmTrack* track) {
    if (!track->mActiveFlag) {
        return;
    }

    f32 volume = 1.0f;
    volume *= GetVolume();
    volume *= track->mTrackInfo.volume / 127.0f;
    volume *= track->mVolume;

    f32 pitchRatio = 1.0f;
    pitchRatio *= GetPitch();

    f32 pan = 0.0f;
    pan += GetPan();
    if (track->mTrackInfo.pan <= 1) {
        pan += (track->mTrackInfo.pan - 63) / 63.0f;
    } else {
        pan += (track->mTrackInfo.pan - 64) / 63.0f;
    }
    pan += track->mPan;

    f32 surroundPan = 0.0f;
    surroundPan += GetSurroundPan();

    f32 lpfFreq = 1.0f;
    lpfFreq += GetLpfFreq();

    int biquadType = GetBiquadFilterType();
    f32 biquadValue = GetBiquadFilterValue();

    int remoteFilter = 0;
    remoteFilter += GetRemoteFilter();

    f32 mainSend = 0.0f;
    mainSend += GetMainSend();

    f32 fxsend[AUX_BUS_NUM];
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        fxsend[i] = 0.0f;
        fxsend[i] += GetFxSend(AuxBus(i));
    }

    f32 remoteOutVolume[WPAD_MAX_CONTROLLERS];
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        remoteOutVolume[i] = GetRemoteOutVolume(i);
    }

    ut::AutoInterruptLock lock;
    Voice* voice = track->mVoice;
    if (voice != NULL) {
        voice->SetVolume(volume);
        voice->SetPitch(pitchRatio);
        voice->SetPan(pan);
        voice->SetSurroundPan(surroundPan);
        voice->SetLpfFreq(lpfFreq);
        voice->SetBiquadFilter(biquadType, biquadValue);
        voice->SetRemoteFilter(remoteFilter);
        voice->SetOutputLine(GetOutputLine());
        voice->SetMainOutVolume(GetMainOutVolume());
        voice->SetMainSend(mainSend);
        for (int i = 0; i < AUX_BUS_NUM; i++) {
            AuxBus bus = static_cast<AuxBus>(i);
            voice->SetFxSend(bus, fxsend[i]);
        }
        for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
            voice->SetRemoteOutVolume(i, remoteOutVolume[i]);
        }

        for (int i = 0; i < mVoiceOutCount; i++) {
            voice->SetVoiceOutParam(i, GetVoiceOutParam(i));
        }
    }
}

bool StrmPlayer::CheckDiskDriveError() const {
    ut::DvdFileStream* dvdFileStream =
        ut::DynamicCast<ut::DvdFileStream*>(mFileStream);
    if (dvdFileStream == NULL)
        return false;

    s32 driveStatus = DVDGetDriveStatus();

    if (driveStatus == DVD_STATE_IDLE || driveStatus == DVD_STATE_BUSY) {
        return false;
    } else {
        return true;
    }
}

void StrmPlayer::UpdateBuffer() {
    if (!mStartedFlag) {
        return;
    }
    if (!mTracks[0].mActiveFlag) {
        return;
    }

    Voice* voice = mTracks[0].mVoice;
    if (voice == NULL) {
        return;
    }
    if (!voice->IsRun()) {
        return;
    }

    if (CheckDiskDriveError()) {
        mLoadWaitFlag = true;
        UpdatePauseStatus();
    }

    if (!mPlayFinishFlag && !mNoRealtimeLoadFlag && !mLoadWaitFlag) {
        u32 sample = voice->GetCurrentPlayingSample();
        int axCurrentBlockIndex = sample / mStrmInfo.blockSamples;

        while (mPlayingBufferBlockIndex != axCurrentBlockIndex) {
            if (!mLoadWaitFlag) {
                if (!mStrmDataLoadTaskList.IsEmpty() &&
                    mLoadWaitCount >= mBufferBlockCountBase - 2) {
                    mLoadingDelayFlag = true;
                    mLoadWaitFlag = true;
                    UpdatePauseStatus();
                    break;
                }
            }

            UpdatePlayingBlockIndex();
            UpdateLoadingBlockIndex();
        }
    }
}

void StrmPlayer::UpdateLoopAddress(u32 loopStartSamples, u32 loopEndSamples) {
    ut::AutoInterruptLock lock;

    for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {
        StrmTrack& track = mTracks[trackIndex];
        if (!track.mActiveFlag)
            continue;
        Voice* voice = track.mVoice;
        if (voice == NULL)
            continue;

        for (int channelIndex = 0; channelIndex < track.mTrackInfo.channelCount;
             channelIndex++) {
            StrmChannel* channel =
                GetTrackChannel(mTracks[trackIndex], channelIndex);

            voice->SetLoopStart(channelIndex, channel->bufferAddress,
                                loopStartSamples);
            voice->SetLoopEnd(channelIndex, channel->bufferAddress,
                              loopEndSamples);
        }
        voice->SetLoopFlag(TRUE);
    }
}

void StrmPlayer::UpdatePlayingBlockIndex() {
    mPlayingDataBlockIndex++;

    if (mPlayingDataBlockIndex > mLastBlockIndex) {
        if (mStrmInfo.loopFlag) {
            mPlayingDataBlockIndex = mLoopStartBlockIndex;

            if (mLoopCounter < INT_MAX) {
                mLoopCounter++;
            }

            UpdateLoopAddress(0, mPlayingBufferBlockCount *
                                     mStrmInfo.blockSamples);
        } else {
            NW4R_ASSERT(false, 1370);
        }
    }

    mPlayingBufferBlockIndex++;

    if (mPlayingBufferBlockIndex >= mPlayingBufferBlockCount) {
        mPlayingBufferBlockIndex = 0;
        mPlayingBufferBlockCount = mLoadingBufferBlockCount;

        UpdateLoopAddress(0, mPlayingBufferBlockCount * mStrmInfo.blockSamples);
    }

    if (mPlayingBufferBlockIndex == mPlayingBufferBlockCount - 1) {
        if (!mSkipUpdateAdpcmLoop && mValidAdpcmLoop) {

            for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {
                StrmTrack& track = mTracks[trackIndex];
                if (!track.mActiveFlag)
                    continue;
                Voice* voice = track.mVoice;
                if (voice == NULL)
                    continue;

                if (voice->GetFormat() == SAMPLE_FORMAT_DSP_ADPCM) {
                    NW4R_WARNING(mValidAdpcmLoop, 1402,
                                 "AdpcmLoop can not update!");

                    ut::AutoInterruptLock lock;

                    for (int channelIndex = 0;
                         channelIndex < track.mTrackInfo.channelCount;
                         channelIndex++) {
                        StrmChannel* channel =
                            GetTrackChannel(track, channelIndex);

                        AdpcmLoopParam loop;
                        loop.loop_pred_scale = channel->adpcmPredScale;
                        loop.loop_yn1 = 0;
                        loop.loop_yn2 = 0;

                        voice->SetAdpcmLoop(channelIndex, &loop);
                    }

                    voice->SetVoiceType(AxVoice::VOICE_TYPE_STREAM);
                }
            }
        }
        mValidAdpcmLoop = FALSE;
        mSkipUpdateAdpcmLoop = FALSE;
    }

    if (mPlayingDataBlockIndex == mLastBlockIndex - 1) {
        UpdateDataLoopAddress(mPlayingBufferBlockIndex + 1);
    }
}

void StrmPlayer::UpdateDataLoopAddress(s32 endBufferBlockIndex) {
    if (mStrmInfo.loopFlag) {
        s32 startBlock = endBufferBlockIndex + 1;
        if (startBlock >= mPlayingBufferBlockCount) {
            startBlock -= mPlayingBufferBlockCount;
        }

        ut::AutoInterruptLock lock;

        UpdateLoopAddress(startBlock * mStrmInfo.blockSamples,
                          mStrmInfo.lastBlockSamples +
                              (endBufferBlockIndex * mStrmInfo.blockSamples));

        if (IsAdpcm()) {
            for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {

                StrmTrack& track = mTracks[trackIndex];
                if (!track.mActiveFlag) {
                    continue;
                }

                Voice* voice = track.mVoice;
                if (voice == NULL) {
                    continue;
                }

                if (voice->GetFormat() == SAMPLE_FORMAT_DSP_ADPCM) {
                    voice->SetVoiceType(AxVoice::VOICE_TYPE_NORMAL);
                    for (int channelIndex = 0;
                         channelIndex < track.mTrackInfo.channelCount;
                         channelIndex++) {

                        StrmChannel* channel =
                            GetTrackChannel(track, channelIndex);
                        voice->SetAdpcmLoop(channelIndex,
                                            &channel->adpcmLoopParam);
                    }
                }
            }
            if (endBufferBlockIndex == mPlayingBufferBlockCount - 1) {
                mSkipUpdateAdpcmLoop = TRUE;
            }
        }
        return;
    }
    SetLoopEndToZeroBuffer(endBufferBlockIndex);
}

void StrmPlayer::SetLoopEndToZeroBuffer(int endBufferBlockIndex) {
    {
        ut::AutoInterruptLock lock;

        for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {
            StrmTrack& track = mTracks[trackIndex];
            if (!track.mActiveFlag) {
                continue;
            }
            Voice* voice = track.mVoice;
            if (voice == NULL) {
                continue;
            }

            for (int channelIndex = 0;
                 channelIndex < track.mTrackInfo.channelCount; channelIndex++) {
                StrmChannel* channel = GetTrackChannel(track, channelIndex);

                voice->StopAtPoint(channelIndex, channel->bufferAddress,
                                   endBufferBlockIndex *
                                           mStrmInfo.blockSamples +
                                       mStrmInfo.lastBlockSamples);
            }
        }
    }

    mPlayFinishFlag = TRUE;
}

void StrmPlayer::UpdateLoadingBlockIndex() {
    ++mLoadWaitCount;

    if (mLoadFinishFlag) {
        return;
    }

    u32 blockSize =
        mLoadingDataBlockIndex < static_cast<s32>(mStrmInfo.numBlocks - 1)
            ? mStrmInfo.blockSize
            : mStrmInfo.lastBlockPaddedSize;

    u32 loadSize = blockSize * mChannelCount + mStrmInfo.blockHeaderOffset;

    s32 loadOffset =
        mStrmInfo.dataOffset +
        mLoadingDataBlockIndex * (mStrmInfo.blockHeaderOffset +
                                  mStrmInfo.blockSize * mStrmInfo.numChannels);

    bool needUpdateAdpcmLoop = mLoadingBufferBlockIndex == 0 && IsAdpcm();

    StrmDataLoadTask* pTask = mStrmDataLoadTaskPool.Alloc();
    pTask->mStrmPlayer = this;
    pTask->fileStream = mFileStream;
    pTask->mSize = loadSize;
    pTask->mOffset = loadOffset;
    pTask->mBlockSize = blockSize;
    pTask->mBufferBlockIndex = mLoadingBufferBlockIndex;
    pTask->mNeedUpdateAdpcmLoop = needUpdateAdpcmLoop;

    ut::AutoInterruptLock lock;
    mStrmDataLoadTaskList.PushBack(pTask);

    TaskManager::GetInstance().AppendTask(
        pTask, mStartedFlag ? TaskManager::PRIORITY_HIGH
                            : TaskManager::PRIORITY_MIDDLE);

    mLoadingDataBlockIndex++;

    if (mLoadingDataBlockIndex > mLastBlockIndex) {
        if (mStrmInfo.loopFlag) {
            mLoadingDataBlockIndex = mLoopStartBlockIndex;
        } else {
            mLoadFinishFlag = TRUE;
            return;
        }
    }

    mLoadingBufferBlockIndex++;

    if (mLoadingBufferBlockIndex >= mLoadingBufferBlockCount) {
        mLoadingBufferBlockIndex = 0;
        mLoadingBufferBlockCount = CalcLoadingBufferBlockCount();
    }
}

void StrmPlayer::UpdatePauseStatus() {
    ut::AutoInterruptLock lock;

    bool pauseStatus = FALSE;
    if (mPauseFlag) {
        pauseStatus = TRUE;
    }
    if (mLoadWaitFlag) {
        pauseStatus = TRUE;
    }

    if (pauseStatus != mPauseStatus) {
        for (int trackIndex = 0; trackIndex < mTrackCount; trackIndex++) {

            if (!mTracks[trackIndex].mActiveFlag) {
                continue;
            }

            Voice* voice = mTracks[trackIndex].mVoice;
            if (voice != NULL) {
                voice->Pause(pauseStatus);
            }
        }
        mPauseStatus = pauseStatus;
    }
}

int StrmPlayer::CalcLoadingBufferBlockCount() const {
    int restBlocks = (mLastBlockIndex - mLoadingDataBlockIndex) + 1;
    int loopBlocks = (mLastBlockIndex - mLoopStartBlockIndex) + 1;

    if ((mBufferBlockCountBase + 1 - restBlocks) % loopBlocks == 0) {
        return mBufferBlockCountBase + 1;
    }

    return mBufferBlockCountBase;
}

bool StrmPlayer::CalcStartOffset(s32* startBlockIndex, u32* startBlockOffset,
                                 s32* loopCount) {
    if (mStrmInfo.blockSamples == 0) {
        return FALSE;
    }

    int startOffsetSamples;
    if (mStartOffsetType == START_OFFSET_TYPE_SAMPLE) {
        startOffsetSamples = mStartOffset;
    } else if (mStartOffsetType == START_OFFSET_TYPE_MILLISEC) {
        startOffsetSamples =
            (mStartOffset * static_cast<s64>(mStrmInfo.sampleRate)) / 1000;
    }

    *loopCount = 0;

    if (startOffsetSamples >= mStrmInfo.loopEnd) {
        if (mStrmInfo.loopFlag) {
            s32 loopStart = mStrmInfo.loopStart;
            s32 loopEnd = mStrmInfo.loopEnd;
            s32 loopLength = loopEnd - loopStart;

            s32 startOffset2 = startOffsetSamples - loopEnd;
            *loopCount = startOffset2 / loopLength + 1;

            s32 startLoop = startOffset2 / loopLength;
            startOffsetSamples =
                loopStart + (startOffset2 - (startLoop * loopLength));
        } else {
            return FALSE;
        }
    }

    *startBlockIndex =
        startOffsetSamples / static_cast<s32>(mStrmInfo.blockSamples);
    *startBlockOffset = startOffsetSamples % mStrmInfo.blockSamples;

    return TRUE;
}

void StrmPlayer::VoiceCallbackFunc(Voice* voice,
                                   Voice::VoiceCallbackStatus status,
                                   void* arg) {
    StrmTrack* track = reinterpret_cast<StrmTrack*>(arg);

    NW4R_NULL_ASSERT(track, 1762);
    NW4R_ASSERT(track->mVoice == voice, 1764);

    ut::AutoInterruptLock lock;

    switch (status) {
    case Voice::CALLBACK_STATUS_FINISH_WAVE:
    case Voice::CALLBACK_STATUS_CANCEL:
        voice->Free();
        track->mVoice = NULL;
        break;
    case Voice::CALLBACK_STATUS_DROP_VOICE:
    case Voice::CALLBACK_STATUS_DROP_DSP:
        track->mVoice = NULL;
        break;
    default:
        NW4R_ASSERTMSG(false, 1780, "Unknown Voice callback status %d", status);
        return;
    }
}

void StrmPlayer::SetAdpcmLoopContext(int channelNum, u16* predScale) {
    if (!IsAdpcm()) {
        return;
    }

    for (int channelIndex = 0;
         channelIndex < channelNum && channelIndex < STRM_CHANNEL_NUM;
         channelIndex++) {
        mChannels[channelIndex].adpcmPredScale = predScale[channelIndex];
    }

    mValidAdpcmLoop = TRUE;
}

StrmPlayer::StrmChannel* StrmPlayer::GetTrackChannel(const StrmTrack& track,
                                                     int channelIndex) {
    if (channelIndex >= STRM_CHANNEL_NUM_PER_TRACK)
        return NULL;

    int index = track.mTrackInfo.channelIndexTable[channelIndex];
    if (index >= STRM_CHANNEL_NUM)
        return NULL;

    return &mChannels[index];
}

void StrmPlayer::SetTrackVolume(u32 trackBitFlag, f32 volume) {
    ut::AutoInterruptLock lock;

    for (int trackNo = 0; trackNo < mTrackCount && trackBitFlag != 0;
         trackNo++, trackBitFlag >>= 1) {

        if ((trackBitFlag & 0x01) == 0) {
            continue;
        }

        mTracks[trackNo].mVolume = volume;
    }
}

StrmPlayer::StrmTrack* StrmPlayer::GetPlayerTrack(int trackNo) {
    if (trackNo > STRM_TRACK_NUM - 1)
        return NULL;

    return &mTracks[trackNo];
}

StrmPlayer::StrmHeaderLoadTask::StrmHeaderLoadTask()
    : player(NULL), fileStream(NULL), startOffset(0) {}

void StrmPlayer::StrmHeaderLoadTask::Execute() {
    if (!player->LoadHeader(fileStream, startOffsetType, startOffset)) {
        player->SetTaskErrorFlag();
    }
}

void StrmPlayer::StrmHeaderLoadTask::Cancel() {}

void StrmPlayer::StrmHeaderLoadTask::OnCancel() {
    player->SetTaskCancelFlag();

    if (fileStream != NULL && fileStream->CanCancel()) {
        if (fileStream->CanAsync()) {
            fileStream->CancelAsync(NULL, NULL);
        } else {
            fileStream->Cancel();
        }
    }
}

StrmPlayer::StrmDataLoadTask::StrmDataLoadTask()
    : mStrmPlayer(NULL),
      fileStream(NULL),
      mSize(0),
      mOffset(0),
      mBlockSize(0),
      mBufferBlockIndex(-1),
      mNeedUpdateAdpcmLoop(FALSE) {}

void StrmPlayer::StrmDataLoadTask::Execute() {
    if (!mStrmPlayer->LoadStreamData(fileStream, mOffset, mSize, mBlockSize,
                                     mBufferBlockIndex, mNeedUpdateAdpcmLoop)) {
        mStrmPlayer->SetTaskErrorFlag();
    }

    ut::AutoInterruptLock lock;
    mStrmPlayer->mStrmDataLoadTaskList.Erase(this);
    mStrmPlayer->mStrmDataLoadTaskPool.Free(this);

    --mStrmPlayer->mLoadWaitCount;
}

void StrmPlayer::StrmDataLoadTask::Cancel() {
    ut::AutoInterruptLock lock;
    mStrmPlayer->mStrmDataLoadTaskList.Erase(this);
    mStrmPlayer->mStrmDataLoadTaskPool.Free(this);
}

void StrmPlayer::StrmDataLoadTask::OnCancel() {
    mStrmPlayer->SetTaskCancelFlag();

    if (fileStream != NULL && fileStream->CanCancel()) {
        if (fileStream->CanAsync()) {
            fileStream->CancelAsync(NULL, NULL);
        } else {
            fileStream->Cancel();
        }
    }
}

} // namespace detail
} // namespace snd
} // namespace nw4r
