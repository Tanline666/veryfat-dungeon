#include <nw4r/math.h>
#include <nw4r/snd.h>

#include <cmath>

namespace nw4r {
namespace snd {
namespace {

Sound3DEngine sSound3DEngine;

} // namespace

Sound3DManager::Sound3DManager()
    : mMaxPriorityReduction(32),
      mPanRange(0.9f),
      mSonicVelocity(0.0f),
      mBiquadFilterType(NULL),
      mSound3DEngine(&sSound3DEngine) {}

u32 Sound3DManager::GetRequiredMemSize(const SoundArchive* pArchive) {
    u32 numParam = 0;

    SoundArchive::SoundArchivePlayerInfo playerInfo;
    if (pArchive->ReadSoundArchivePlayerInfo(&playerInfo)) {
        numParam += playerInfo.seqSoundCount;
        numParam += playerInfo.strmSoundCount;
        numParam += playerInfo.waveSoundCount;
    }

    return numParam * sizeof(Sound3DParam);
}

bool Sound3DManager::Setup(const SoundArchive* pArchive, void* pBuffer,
                           u32 size) {
#pragma unused(pArchive)

    mParamPool.Create(pBuffer, size);
    return true;
}

void Sound3DManager::SetEngine(Sound3DEngine* engine) {
    mSound3DEngine = engine;
}

void Sound3DManager::detail_UpdateAmbientParam(const void* arg, u32 soundId,
                                               int voiceOutCount,
                                               SoundAmbientParam* param) {
    const Sound3DParam* actorParam = static_cast<const Sound3DParam*>(arg);

    if (mSound3DEngine) {
        mSound3DEngine->UpdateAmbientParam(this, actorParam, soundId,
                                           voiceOutCount, param);
    }
}

int Sound3DManager::detail_GetAmbientPriority(const void* arg, u32 soundId) {
    const Sound3DParam* actorParam = static_cast<const Sound3DParam*>(arg);
    int priority = 0;

    if (mSound3DEngine) {
        priority =
            mSound3DEngine->GetAmbientPriority(this, actorParam, soundId);
    }

    return priority;
}

int Sound3DManager::detail_GetRequiredVoiceOutCount(const void* arg,
                                                    u32 soundId) {
    const Sound3DParam* actorParam = static_cast<const Sound3DParam*>(arg);
    int voiceOutCount = 1;

    if (mSound3DEngine) {
        voiceOutCount =
            mSound3DEngine->GetRequiredVoiceOutCount(this, actorParam, soundId);
    }

    return voiceOutCount;
}

void* Sound3DManager::detail_AllocAmbientArg(u32 argSize) {
    if (argSize != sizeof(Sound3DParam))
        return NULL;
    return mParamPool.Alloc();
}

void Sound3DManager::detail_FreeAmbientArg(void* arg,
                                           const detail::BasicSound* sound) {
#pragma unused(sound)
    Sound3DParam* actorParam = static_cast<Sound3DParam*>(arg);
    mParamPool.Free(actorParam);
}

Sound3DParam::Sound3DParam()
    : ctrlFlag(0),
      decayCurve(DECAY_CURVE_LOGARITHMIC),
      decayRatio(128),
      dopplerFactor(0),
      actorUserParam(0),
      soundUserParam(0) {}

} // namespace snd
} // namespace nw4r
