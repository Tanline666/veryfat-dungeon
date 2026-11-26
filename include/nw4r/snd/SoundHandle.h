#ifndef NW4R_SND_SOUND_HANDLE_H
#define NW4R_SND_SOUND_HANDLE_H
#include <nw4r/types_nw4r.h>

#include <nw4r/snd/BasicSound.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {

class SoundHandle : private ut::NonCopyable {
public:
    SoundHandle() : mSound(NULL) {}
    ~SoundHandle() {
        DetachSound();
    }

    void detail_AttachSound(detail::BasicSound* pSound);
    void detail_AttachSoundAsTempHandle(detail::BasicSound* pSound);

    bool IsAttachedSound() const {
        return mSound != NULL;
    }

    detail::BasicSound* detail_GetAttachedSound() {
        return mSound;
    }

    void DetachSound();

    bool IsPrepared() const {
        if (IsAttachedSound()) {
            return mSound->IsPrepared();
        }

        return false;
    }

    u32 GetId() const {
        if (IsAttachedSound()) {
            return mSound->GetId();
        }

        return -1;
    }

    void StartPrepared() {
        if (IsAttachedSound()) {
            mSound->StartPrepared();
        }
    }
    void Stop(int frames) {
        if (IsAttachedSound()) {
            mSound->Stop(frames);
        }
    }

    void Pause(bool flag, int frames) {
        if (IsAttachedSound()) {
            mSound->Pause(flag, frames);
        }
    }

    void SetVolume(f32 volume, int frames) {
        if (IsAttachedSound()) {
            mSound->SetVolume(volume, frames);
        }
    }
    void SetPitch(f32 pitch) {
        if (IsAttachedSound()) {
            mSound->SetPitch(pitch);
        }
    }
    void SetPan(f32 pan) {
        if (IsAttachedSound()) {
            mSound->SetPan(pan);
        }
    }
    void SetSurroundPan(f32 pan) {
        if (IsAttachedSound()) {
            mSound->SetSurroundPan(pan);
        }
    }
    void SetLpfFreq(f32 freq) {
        if (IsAttachedSound()) {
            mSound->SetLpfFreq(freq);
        }
    }

    /**
     * @~english @brief Sets the output speaker.
     * @~japanese @brief 出力するスピーカーを設定する。
     *
     * @~english @param lineFlag Output speaker bitflag
     * @~japanese @param lineFlag 出力するスピーカーのビットフラグ
     */
    void SetOutputLine(int lineFlag) {
        if (IsAttachedSound()) {
            mSound->SetOutputLine(lineFlag);
        }
    }

    /**
     * @~english @brief Sets the main output volume.
     * @~japanese @brief メイン出力に対する音量を変更する。
     *
     * @~english @param volume Scale of how much to change the volume
     * @~japanese @param volume 変更する音量の倍率
     */
    void SetMainOutVolume(f32 volume) {
        if (IsAttachedSound()) {
            mSound->SetMainOutVolume(volume);
        }
    }

    /**
     * @~english @brief Sets a remote's output volume.
     * @~japanese @brief リモコンの出力音量を設定する。
     *
     * @~english @param remoteIndex Remote channel number
     * @~japanese @param remoteIndex リモコンのチャンネル番号
     * @~english @param volume Scale of how much to change the volume
     * @~japanese @param volume 変更する音量の倍率
     */
    void SetRemoteOutVolume(int remoteIndex, f32 volume) {
        if (IsAttachedSound()) {
            mSound->SetRemoteOutVolume(remoteIndex, volume);
        }
    }

    void SetFxSend(AuxBus bus, f32 send) {
        if (IsAttachedSound()) {
            mSound->SetFxSend(bus, send);
        }
    }

private:
    detail::BasicSound* mSound; // at 0x0
};

} // namespace snd
} // namespace nw4r

#endif
