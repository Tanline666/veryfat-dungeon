#ifndef NW4R_SND_STRM_PLAYER_H
#define NW4R_SND_STRM_PLAYER_H
#include <nw4r/types_nw4r.h>

#include <nw4r/snd/BasicPlayer.h>
#include <nw4r/snd/InstancePool.h>
#include <nw4r/snd/SoundThread.h>
#include <nw4r/snd/StrmChannel.h>
#include <nw4r/snd/StrmFile.h>
#include <nw4r/snd/Task.h>
#include <nw4r/snd/Voice.h>
#include <nw4r/ut.h>

#include <revolution/OS.h>

namespace nw4r {
namespace snd {
namespace detail {

class StrmPlayer : public BasicPlayer, public SoundThread::PlayerCallback {
    friend class StrmHeaderLoadTask;
    friend class StrmDataLoadTask;

public:
    static const int STRM_TRACK_NUM = 8;
    static const int STRM_CHANNEL_NUM = 16;
    static const int STRM_CHANNEL_NUM_PER_TRACK = 2;

    static const int LOAD_BUFFER_CHANNEL_NUM = 2;
    static const int BUFFER_BLOCK_COUNT_MAX = 32;

    enum SetupResult {
        SETUP_SUCCESS,
        SETUP_ERR_CANNOT_ALLOCATE_BUFFER,
        SETUP_ERR_UNKNOWN
    };

    enum StartOffsetType {
        START_OFFSET_TYPE_SAMPLE,
        START_OFFSET_TYPE_MILLISEC
    };

    struct StrmTrack {
        bool mActiveFlag;                         //!< //!< // at 0x0
        Voice* mVoice;                            //!< //!< // at 0x4
        StrmFileReader::StrmTrackInfo mTrackInfo; //!< //!< // at 0x8
        f32 mVolume;                              //!< //!< // at 0x30
        f32 mPan;                                 //!< //!< // at 0x34
    };

public:
    StrmPlayer();
    virtual ~StrmPlayer(); //!< // at 0x8

    virtual bool Start(); //!< // at 0xC
    /**
     * @~english @brief Stops playback of a stream.
     * @~japanese @brief ストリームの再生を停止する。
     */
    virtual void Stop();           //!< // at 0x10
    virtual void Pause(bool flag); //!< // at 0x14

    virtual bool IsActive() const {
        return mActiveFlag;
    } //!< // at 0x18
    virtual bool IsStarted() const {
        return mStartedFlag;
    } //!< // at 0x1C
    virtual bool IsPause() const {
        return mPauseFlag;
    }; //!< // at 0x20

    virtual void OnUpdateFrameSoundThread() {
        Update();
    } //!< // at 0xC
    virtual void OnUpdateVoiceSoundThread() {
        UpdateBuffer();
    } //!< // at 0x10
    virtual void OnShutdownSoundThread() {
        Stop();
    } //!< // at 0x14

    bool IsPrepared() const {
        return mPreparedFlag;
    }

    void SetTaskErrorFlag() {
        mTaskErrorFlag = true;
    }
    void SetTaskCancelFlag() {
        mTaskCancelFlag = true;
    }

    SetupResult Setup(StrmBufferPool* bufferPool, int allocChannelCount,
                      u16 allocTrackFlag, int voiceOutCount);
    void Shutdown();

    bool Prepare(ut::FileStream* pFileStream, StartOffsetType offsetType,
                 int offset);
    void InitParam();

    void Update();

    void SetTrackVolume(u32 trackBitFlag, f32 volume);

    StrmTrack* GetPlayerTrack(int trackNo);

private:
    /******************************************************************************
     * StrmHeaderLoadTask
     ******************************************************************************/
    class StrmHeaderLoadTask : public Task {
    public:
        StrmHeaderLoadTask();

        virtual void Execute();  //!< // at 0xC
        virtual void Cancel();   //!< // at 0x10
        virtual void OnCancel(); //!< // at 0x14

    public:
        StrmPlayer* player;              //!< // at 0x10
        ut::FileStream* fileStream;      //!< // at 0x14
        StartOffsetType startOffsetType; //!< // at 0x18
        s32 startOffset;                 //!< // at 0x1C
    };

    /**
     * @~english @brief Struct representing a channel within an audio stream.
     * @~japanese @brief
     * オーディオストリーム中のチャンネルを表現するストラクト。
     */
    struct StrmChannel {
        void* bufferAddress;           //!< // at 0x0
        AdpcmParam adpcmParam;         //!< // at 0x4
        AdpcmLoopParam adpcmLoopParam; //!< // at 0x2C
        u16 adpcmPredScale;            //!< // at 0x32
    };

    /******************************************************************************
     * StrmDataLoadTask
     ******************************************************************************/
    class StrmDataLoadTask : public Task {
    public:
        StrmDataLoadTask();

        virtual void Execute();  //!< // at 0xC
        virtual void Cancel();   //!< // at 0x10
        virtual void OnCancel(); //!< // at 0x14

    public:
        StrmPlayer* mStrmPlayer;    //!< // at 0x10
        ut::FileStream* fileStream; //!< // at 0x14
        u32 mSize;                  //!< // at 0x18
        s32 mOffset;                //!< // at 0x1C
        u32 mBlockSize;             //!< // at 0x20
        s32 mBufferBlockIndex;      //!< // at 0x24
        bool mNeedUpdateAdpcmLoop;  //!< // at 0x28

        NW4R_UT_LINKLIST_NODE_DECL(); //!< // at 0x2C
    };

    NW4R_UT_LINKLIST_TYPEDEF_DECL(StrmDataLoadTask);

    static const int DATA_BLOCK_COUNT_MIN = 4;
    static const int DATA_BLOCK_COUNT_MAX = 32;
    static const int DATA_BLOCK_SIZE_MAX = 0x2000;

    static const int LOAD_BUFFER_SIZE = 0x4000;

private:
    bool LoadHeader(ut::FileStream* pFileStream, StartOffsetType offsetType,
                    int offset);
    bool LoadStreamData(ut::FileStream* pFileStream, int offset, u32 size,
                        u32 blockSize, int blockIndex,
                        bool needUpdateAdpcmLoop);

    bool CheckDiskDriveError() const;

    bool SetupPlayer();

    bool AllocChannels(int channels, int voices);
    void FreeChannels();

    bool AllocVoices(int voiceOutCount);
    void FreeStrmBuffers();
    void FreeVoices();
    bool AllocStrmBuffers();

    void UpdateBuffer();
    void UpdateVoiceParams(StrmTrack* track);
    void UpdateLoopAddress(u32 startSample, u32 endSample);
    void UpdatePlayingBlockIndex();
    void UpdateDataLoopAddress(s32 endBlock);
    void SetLoopEndToZeroBuffer(int endBlock);
    void UpdateLoadingBlockIndex();
    void UpdatePauseStatus();

    int CalcLoadingBufferBlockCount() const;
    bool CalcStartOffset(s32* pBlockIndex, u32* pBlockOffset, s32* pLoopCount);

    static void VoiceCallbackFunc(Voice* pDropVoice,
                                  Voice::VoiceCallbackStatus status,
                                  void* pCallbackArg);

    StrmChannel* GetTrackChannel(const StrmTrack& track, int channelIndex);

    void SetAdpcmLoopContext(int channels, u16* predScale);

    bool IsAdpcm() const {
        return mStrmInfo.sampleFormat == SAMPLE_FORMAT_DSP_ADPCM;
    }
    static u32 GetSampleByByte(u32 byte, SampleFormat format);

private:
    StrmFileReader::StrmInfo mStrmInfo; //!< // at 0xC0

    bool mSetupFlag;           //!< // at 0x100
    bool mActiveFlag;          //!< // at 0x101
    bool mStartedFlag;         //!< // at 0x102
    bool mPreparedFlag;        //!< // at 0x103
    bool mTaskErrorFlag;       //!< // at 0x104
    bool mTaskCancelFlag;      //!< // at 0x105
    bool mLoadingDelayFlag;    //!< // at 0x106
    bool mPauseFlag;           //!< // at 0x107
    bool mPauseStatus;         //!< // at 0x108
    bool mLoadWaitFlag;        //!< // at 0x109
    bool mNoRealtimeLoadFlag;  //!< // at 0x10A
    bool mSkipUpdateAdpcmLoop; //!< // at 0x10B
    bool mValidAdpcmLoop;      //!< // at 0x10C
    bool mPlayFinishFlag;      //!< // at 0x10D
    bool mLoadFinishFlag;      //!< // at 0x10E
    bool mAllocStrmBufferFlag; //!< // at 0x10F

    s32 mLoopCounter;    //!< // at 0x110
    int mPrepareCounter; //!< // at 0x114

    int mChangeNumBlocks;      //!< // at 0x118
    int mDataBlockSize;        //!< // at 0x11C
    int mBufferBlockCount;     //!< // at 0x120
    int mBufferBlockCountBase; //!< // at 0x124

    int mLoadingBufferBlockCount; //!< // at 0x128
    int mLoadingBufferBlockIndex; //!< // at 0x12C
    int mLoadingDataBlockIndex;   //!< // at 0x130

    int mPlayingBufferBlockCount; //!< // at 0x134
    int mPlayingBufferBlockIndex; //!< // at 0x138
    int mPlayingDataBlockIndex;   //!< // at 0x13C
    int mLoopStartBlockIndex;     //!< // at 0x140
    int mLastBlockIndex;          //!< // at 0x144
    volatile int mLoadWaitCount;  //!< // at 0x148

    StartOffsetType mStartOffsetType; //!< // at 0x14C
    int mStartOffset;                 //!< // at 0x150

    StrmHeaderLoadTask mStrmHeaderLoadTask;               //!< // at 0x154
    StrmDataLoadTaskList mStrmDataLoadTaskList;           //!< // at 0x174
    InstancePool<StrmDataLoadTask> mStrmDataLoadTaskPool; //!< // at 0x180
    StrmDataLoadTask
        mStrmDataLoadTaskArea[DATA_BLOCK_COUNT_MAX]; //!< // at 0x184

    StrmBufferPool* mBufferPool; //!< // at 0x804
    ut::FileStream* mFileStream; //!< // at 0x808
    s32 mTrackCount;             //!< // at 0x80C
    s32 mChannelCount;           //!< // at 0x810
    s32 mVoiceOutCount;          //!< // at 0x814

    StrmChannel mChannels[STRM_CHANNEL_NUM]; //!< // at 0x818
    StrmTrack mTracks[STRM_TRACK_NUM];

    static u8 sLoadBuffer[LOAD_BUFFER_SIZE] ALIGN(32);
    static OSMutex sLoadBufferMutex;

    static bool sStaticInitFlag;
};

} // namespace detail
} // namespace snd
} // namespace nw4r

#endif
