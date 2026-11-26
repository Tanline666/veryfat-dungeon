#ifndef NW4R_SND_SOUND_ARCHIVE_PLAYER_H
#define NW4R_SND_SOUND_ARCHIVE_PLAYER_H
#include <nw4r/types_nw4r.h>

#include <nw4r/snd/DisposeCallback.h>
#include <nw4r/snd/MmlParser.h>
#include <nw4r/snd/MmlSeqTrackAllocator.h>
#include <nw4r/snd/NoteOnCallback.h>
#include <nw4r/snd/SeqSound.h>
#include <nw4r/snd/SoundArchive.h>
#include <nw4r/snd/SoundInstanceManager.h>
#include <nw4r/snd/SoundStartable.h>
#include <nw4r/snd/StrmChannel.h>
#include <nw4r/snd/StrmSound.h>
#include <nw4r/snd/Util.h>
#include <nw4r/snd/WaveSound.h>
#include <nw4r/snd/WsdPlayer.h>

namespace nw4r {
namespace snd {

// Forward declarations
class SoundMemoryAllocatable;
class SoundPlayer;

namespace detail {
class SeqTrackAllocator;
} // namespace detail

/******************************************************************************
 *
 * SoundArchivePlayer_FileManager
 *
 ******************************************************************************/
class SoundArchivePlayer_FileManager {
public:
    virtual const void* GetFileAddress(int id) const = 0;         //!< // at 0x8
    virtual const void* GetFileWaveDataAddress(int id) const = 0; //!< // at 0xC
};

/******************************************************************************
 *
 * SoundArchivePlayer
 *
 ******************************************************************************/
class SoundArchivePlayer : public detail::DisposeCallback,
                           public SoundStartable {
private:
    static const int DEFAULT_STREAM_BLOCK_COUNT = 5;

public:
    SoundArchivePlayer();
    virtual ~SoundArchivePlayer(); //!< // at 0x8

    virtual void InvalidateData(const void* pStart,
                                const void* pEnd); //!< // at 0xC

    virtual void InvalidateWaveData(const void* pStart,
                                    const void* pEnd); //!< // at 0x10

    virtual u32 detail_ConvertLabelStringToSoundId(const char* pLabel) {
        return mSoundArchive->ConvertLabelStringToSoundId(pLabel);
    } //!< // at 0x2C

protected:
    virtual StartResult
    detail_SetupSound(SoundHandle* pHandle, u32 id, bool hold,
                      const StartInfo* pStartInfo); //!< // at 0x28
public:
    bool IsAvailable() const;

    bool Setup(const SoundArchive* pArchive, void* pMramBuffer,
               u32 mramBufferSize, void* pStrmBuffer, u32 strmBufferSize);

    void Shutdown();

    u32 GetRequiredMemSize(const SoundArchive* pArchive);
    u32 GetRequiredStrmBufferSize(const SoundArchive* pArchive);

    void Update();

    StartResult
    detail_SetupSoundImpl(SoundHandle* handle, u32 soundId,
                          detail::BasicSound::AmbientInfo* ambientArgInfo,
                          SoundActor* actor, bool holdFlag,
                          const StartInfo* startInfo);

    const SoundArchive& GetSoundArchive() const;

    SoundPlayer& GetSoundPlayer(u32 idx);
    SoundPlayer& GetSoundPlayer(int idx) {
        return GetSoundPlayer(static_cast<u32>(idx));
    }

    const void* detail_GetFileAddress(u32 id) const;
    const void* detail_GetFileWaveDataAddress(u32 id) const;

    const void* GetGroupAddress(u32 id) const;
    void SetGroupAddress(u32 id, const void* pAddr);

    const void* GetGroupWaveDataAddress(u32 id) const;
    void SetGroupWaveDataAddress(u32 id, const void* pAddr);

    bool LoadGroup(u32 id, SoundMemoryAllocatable* pAllocatable, u32 blockSize);
    bool LoadGroup(const char* pLabel, SoundMemoryAllocatable* pAllocatable,
                   u32 blockSize);

    bool LoadGroup(int id, SoundMemoryAllocatable* pAllocatable,
                   u32 blockSize) {
        return LoadGroup(static_cast<u32>(id), pAllocatable, blockSize);
    }
    bool LoadGroup(unsigned int id, SoundMemoryAllocatable* pAllocatable,
                   u32 blockSize) {
        return LoadGroup(static_cast<u32>(id), pAllocatable, blockSize);
    }

    u32 GetSoundPlayerCount() const {
        return mSoundPlayerCount;
    }

    u32 GetFreeSeqSoundCount() const {
        return mSeqSoundInstanceManager.GetFreeCount();
    }
    u32 GetFreeStrmSoundCount() const {
        return mStrmSoundInstanceManager.GetFreeCount();
    }
    u32 GetFreeWaveSoundCount() const {
        return mWaveSoundInstanceManager.GetFreeCount();
    }

private:
    struct Group {
        const void* address;         //!< // at 0x0
        const void* waveDataAddress; //!< // at 0x4
    };
    struct File {
        const void* address;
        const void* waveDataAddress;
    };

    typedef detail::Util::Table<Group> GroupTable;
    typedef detail::Util::Table<File> FileTable;

    /******************************************************************************
     * SeqNoteOnCallback
     ******************************************************************************/
    class SeqNoteOnCallback : public detail::NoteOnCallback {
    public:
        explicit SeqNoteOnCallback(const SoundArchivePlayer& rPlayer)
            : mSoundArchivePlayer(rPlayer) {}

        virtual detail::Channel*
        NoteOn(detail::SeqPlayer* pPlayer, int bankNo,
               const detail::NoteOnInfo& rInfo); //!< // at 0xC

    private:
        const SoundArchivePlayer& mSoundArchivePlayer; //!< // at 0x4
    };

    friend class SoundArchivePlayer::SeqNoteOnCallback;

    /******************************************************************************
     * WsdCallback
     ******************************************************************************/
    class WsdCallback : public detail::WsdPlayer::WsdCallback {
    public:
        explicit WsdCallback(const SoundArchivePlayer& rPlayer)
            : mSoundArchivePlayer(rPlayer) {}

        virtual bool GetWaveSoundData(detail::WaveSoundInfo* pSoundInfo,
                                      detail::WaveSoundNoteInfo* pNoteInfo,
                                      detail::WaveData* pWaveData,
                                      const void* pWsdData, int index,
                                      int noteIndex,
                                      u32 callbackArg) const; //!< // at 0xC

    private:
        const SoundArchivePlayer& mSoundArchivePlayer; //!< // at 0x4
    };

private:
    bool SetupMram(const SoundArchive* pArchive, void* pBuffer, u32 bufferSize);

    detail::PlayerHeap* CreatePlayerHeap(void* pBuffer, u32 bufferSize);

    bool SetupSoundPlayer(const SoundArchive* pArchive, void** ppBuffer,
                          void* pEnd);

    bool CreateGroupAddressTable(const SoundArchive* pArchive, void** ppBuffer,
                                 void* pEnd);

    bool SetupSeqSound(const SoundArchive* pArchive, int sounds,
                       void** ppBuffer, void* pEnd);
    bool SetupWaveSound(const SoundArchive* pArchive, int sounds,
                        void** ppBuffer, void* pEnd);
    bool SetupStrmSound(const SoundArchive* pArchive, int sounds,
                        void** ppBuffer, void* pEnd);
    bool SetupSeqTrack(const SoundArchive* pArchive, int tracks,
                       void** ppBuffer, void* pEnd);
    bool SetupStrmBuffer(const SoundArchive* pArchive, void* pBuffer,
                         u32 bufferSize);

    void UpdateCommonSoundParam(detail::BasicSound* sound,
                                const SoundArchive::SoundInfo* commonInfo);

    StartResult PrepareSeqImpl(
        detail::SeqSound* pSound, const SoundArchive::SoundInfo* pSndInfo,
        const SoundArchive::SeqSoundInfo* pSeqInfo,
        SoundStartable::StartInfo::StartOffsetType startType, int startOffset,
        const void* externalSeqDataAddress, const char* externalSeqStartLabel);

    StartResult PrepareStrmImpl(
        detail::StrmSound* pSound, const SoundArchive::SoundInfo* pSndInfo,
        const SoundArchive::StrmSoundInfo* pStrmInfo,
        SoundStartable::StartInfo::StartOffsetType startType, int startOffset);

    StartResult
    PrepareWaveSoundImpl(detail::WaveSound* pSound,
                         const SoundArchive::SoundInfo* pSndInfo,
                         const SoundArchive::WaveSoundInfo* pWsdInfo,
                         SoundStartable::StartInfo::StartOffsetType startType,
                         int startOffset, int voices);

private:
    const SoundArchive* mSoundArchive;            //!< // at 0x10
    GroupTable* mGroupTable;                      //!< // at 0x14
    FileTable* mFileTable;                        //!< // at 0x18
    SoundArchivePlayer_FileManager* mFileManager; //!< // at 0x18

    SeqNoteOnCallback mSeqCallback;                //!< // at 0x20
    WsdCallback mWsdCallback;                      //!< // at 0x28
    detail::SeqTrackAllocator* mSeqTrackAllocator; //!< // at 0x30

    SeqUserprocCallback mSeqUserprocCallback; //!< // at 0x34
    void* mSeqUserprocCallbackArg;            //!< // at 0x38

    u32 mSoundPlayerCount;      //!< // at 0x3C
    SoundPlayer* mSoundPlayers; //!< // at 0x40

    detail::SoundInstanceManager<detail::SeqSound>
        mSeqSoundInstanceManager; //!< // at 0x44

    detail::SoundInstanceManager<detail::StrmSound>
        mStrmSoundInstanceManager; //!< // at 0x60

    detail::SoundInstanceManager<detail::WaveSound>
        mWaveSoundInstanceManager; //!< // at 0x88

    detail::MmlSeqTrackAllocator mMmlSeqTrackAllocator; //!< // at 0xB0
    detail::StrmBufferPool mStrmBufferPool;             //!< // at 0xBC
    detail::MmlParser mMmlParser;                       //!< // at 0xD4

    void* mSetupBufferAddress; //!< // at 0xD8
    u32 mSetupBufferSize;      //!< // at 0xDC
};

} // namespace snd
} // namespace nw4r

#endif
