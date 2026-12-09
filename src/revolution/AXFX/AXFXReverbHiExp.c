#include <revolution/AXFX.h>
#include <revolution/OS.h>

static void __FreeDelayLine(AXFX_REVERBHI_EXP* fx);

static u32 __EarlySizeTable[8][3] = {
    {157, 479, 829},    //!< 5 ms
    {317, 809, 1117},   //!< 10 ms
    {479, 941, 1487},   //!< 15 ms
    {641, 1259, 1949},  //!< 20 ms
    {797, 1667, 2579},  //!< 25 ms
    {967, 1901, 2903},  //!< 30 ms
    {1123, 2179, 3413}, //!< 35 ms
    {1279, 2477, 3889}  //!< 40 ms
};

static f32 __EarlyCoefTable[8][3] = {
    {0.4f, -1.0f, 0.3f},   //!< 5 ms
    {0.5f, -0.95f, 0.3f},  //!< 10 ms
    {0.6f, -0.9f, 0.3f},   //!< 15 ms
    {0.75f, -0.85f, 0.3f}, //!< 20 ms
    {-0.9f, 0.8f, 0.3f},   //!< 25 ms
    {-1.0f, 0.7f, 0.3f},   //!< 30 ms
    {-1.0f, 0.7f, 0.3f},   //!< 35 ms
    {-1.0f, 0.7f, 0.3f}    //!< 40 ms
};

static u32 __FilterSizeTable[7][8] = {
    {1789, 1999, 2333, 433, 149, 47, 73, 67}, //!< Unknown

    {149, 293, 449, 251, 103, 47, 73, 67},    //!< Metal tank
    {947, 1361, 1531, 433, 137, 47, 73, 67},  //!< Small room
    {1279, 1531, 1973, 509, 149, 47, 73, 67}, //!< Large room
    {1531, 1847, 2297, 563, 179, 47, 73, 67}, //!< Hall
    {1823, 2357, 2693, 571, 137, 47, 73, 67}, //!< Cave
    {1823, 2357, 2693, 571, 179, 47, 73, 67}  //!< Max settings (system only)
};

s32 AXFXReverbHiExpGetMemSize(AXFX_REVERBHI_EXP* fx) {
    s32 i, ch, size = NULL;

    size += __EarlySizeTable[7][2];
    size += (s32)(fx->preDelayTimeMax * 32000.0f);

    for (i = 0; i < 3; i++) {
        size += __FilterSizeTable[6][i];
    }

    for (i = 0; i < 2; i++) {
        size += __FilterSizeTable[6][3 + i];
    }
    size *= 3;

    for (ch = 0; ch < 3; ch++) {
        size += __FilterSizeTable[6][5 + ch];
    }

    return size * 4;
}

BOOL AXFXReverbHiExpSettings(AXFX_REVERBHI_EXP* fx) {
    BOOL result = TRUE;
    BOOL mask = OSDisableInterrupts();

    fx->active |= 1;

    AXFXReverbHiExpShutdown(fx);
    result = AXFXReverbHiExpInit(fx);
    if (result == FALSE) {
        AXFXReverbHiExpShutdown(fx);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    fx->active |= 2;
    fx->active &= ~1;

    return TRUE;
}

void AXFXReverbHiExpShutdown(AXFX_REVERBHI_EXP* fx) {
    BOOL mask = OSDisableInterrupts();
    fx->active |= 1;
    // __FreeDelayLine(fx);
    OSRestoreInterrupts(mask);
}
