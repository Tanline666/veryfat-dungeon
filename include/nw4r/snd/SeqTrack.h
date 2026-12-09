#ifndef NW4R_SND_SEQ_TRACK_H
#define NW4R_SND_SEQ_TRACK_H
#include <nw4r/types_nw4r.h>

#include <nw4r/snd/Channel.h>
#include <nw4r/snd/Lfo.h>

#include <revolution/WPAD.h>

namespace nw4r {
namespace snd {

// Forward declarations
class SeqPlayer;

enum SeqMute { MUTE_OFF, MUTE_NO_STOP, MUTE_RELEASE, MUTE_STOP };

enum ParseResult { PARSE_RESULT_CONTINUE, PARSE_RESULT_FINISH };

namespace detail {

class SeqTrack {
public:
    static const int VARIABLE_NUM = 16;
    static const int PRGNO_MAX = 0xFFFF;

    struct ParserTrackParam {
        const u8* baseAddr;    // at 0x0
        const u8* currentAddr; // at 0x4

        bool cmpFlag;        // at 0x8
        bool noteWaitFlag;   // at 0x9
        bool tieFlag;        // at 0xA
        bool monophonicFlag; // at 0xB

        struct CallStack {
            u8 loopFlag;
            u8 loopCount;
            const u8* address;
        };

        CallStack callStack[3]; // at 0xC
        u8 callStackDepth;      // at 0x24

        s32 wait; // at 0x28

        bool muteFlag;       // at 0x2C
        bool silenceFlag;    // at 0x2D
        bool noteFinishWait; // at 0x2E
        bool portaFlag;      // at 0x2F
        bool damperFlag;     // at 0x30

        int bankNo; // at 0x34
        int prgNo;  // at 0x38

        LfoParam lfoParam; // at 0x3C

        u8 lfoTarget;   // at 0x4C
        f32 sweepPitch; // at 0x50

        MoveValue<u8, s16> volume;      // at 0x54
        MoveValue<s8, s16> pan;         // at 0x5A
        MoveValue<s8, s16> surroundPan; // at 0x60
        MoveValue<s8, s16> pitchBend;   // at 0x66

        u8 volume2;
        u8 velocityRange;
        u8 bendRange;
        s8 initPan;
        s8 transpose;
        u8 priority;
        u8 portaKey;
        u8 portaTime;
        u8 attack;
        u8 decay;
        u8 sustain;
        u8 release;
        s16 envHold;
        u8 mainSend;
        u8 fxSend[AUX_BUS_NUM];
        u8 biquadType;
        f32 lpfFreq;
        f32 biquadValue;
    };

public:
    SeqTrack();
    virtual ~SeqTrack(); // at 0x8

    virtual ParseResult Parse(bool doNoteOn) = 0; // at 0xC

    bool IsOpened() const {
        return mOpenFlag;
    }

    void SetPlayerTrackNo(int no);
    u8 GetPlayerTrackNo() const {
        return mPlayerTrackNo;
    }

    void InitParam();
    void SetSeqData(const void* pBase, s32 offset);

    void Open();
    void Close();

    void UpdateChannelLength();
    void UpdateChannelRelease(Channel* pChannel);

    int ParseNextTick(bool doNoteOn);

    void StopAllChannel();
    void ReleaseAllChannel(int release);
    void PauseAllChannel(bool flag);
    void AddChannel(Channel* pChannel);
    void UpdateChannelParam();
    void FreeAllChannel();

    void SetMute(SeqMute mute);
    void SetVolume(f32 volume);
    void SetPitch(f32 pitch);

    ParserTrackParam& GetParserTrackParam() {
        return mParserTrackParam;
    }

    volatile s16* GetVariablePtr(int idx);

    SeqPlayer* GetSeqPlayer() {
        return mPlayer;
    }
    void SetSeqPlayer(SeqPlayer* pPlayer) {
        mPlayer = pPlayer;
    }

    Channel* GetLastChannel() const {
        return mChannelList;
    }

    Channel* NoteOn(int key, int velocity, s32 length, bool tie);

private:
    static const int DEFAULT_PRIORITY = 64;
    static const int DEFAULT_BENDRANGE = 2;
    static const int DEFAULT_PORTA_KEY = 60;
    static const int DEFAULT_VARIABLE_VALUE = -1;

private:
    static void ChannelCallbackFunc(Channel* pDropChannel,
                                    Channel::ChannelCallbackStatus status,
                                    u32 callbackArg);

private:
    u8 mPlayerTrackNo; // at 0x4
    bool mOpenFlag;    // at 0x5

    f32 mExtVolume;                             // at 0x8
    f32 mExtPitch;                              // at 0xC
    f32 mExtPan;                                // at 0x10
    f32 mExtSurroundPan;                        // at 0x14
    f32 mPanRange;                              // at 0x18
    f32 mExtLpfFreq;                            // at 0x1C
    f32 mExtMainSend;                           // at 0x20
    f32 mExtFxSend[AUX_BUS_NUM];                // at 0x24
    f32 mExtRemoteSend[WPAD_MAX_CONTROLLERS];   // at 0x30
    f32 mExtRemoteFxSend[WPAD_MAX_CONTROLLERS]; // at 0x40

    ParserTrackParam mParserTrackParam;        // at 0x50
    volatile s16 mTrackVariable[VARIABLE_NUM]; // at 0x98
    SeqPlayer* mPlayer;                        // at 0xB8
    Channel* mChannelList;                     // at 0xBC
};

} // namespace detail
} // namespace snd
} // namespace nw4r

#endif
