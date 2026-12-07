#ifndef RVL_SDK_KPR_H
#define RVL_SDK_KPR_H
#ifdef __cplusplus
extern "C" {
#endif

#include <types.h>

typedef enum _KPRMode {
    KPR_MODE_NONE = 0,
    KPR_MODE_ALT_KEYPAD = 1 << 0,
    KPR_MODE_DEADKEY = 1 << 1,
    KPR_MODE_JP_ROMAJI_HIRAGANA = 1 << 2,
    KPR_MODE_JP_ROMAJI_KATAKANA = 1 << 3,
} KPRMode;

typedef struct _KPRQueue {
    wchar_t text[5]; //!< // at 0x0
    KPRMode mode;    //!< // at 0xC
    u8 outCount;     //!< // at 0x10
    u8 inCount;      //!< // at 0x11
    u32 altVal;      //!< // at 0x14
} KPRQueue;

void KPRInitRegionUS(void);
void KPRInitRegionJP(void);
void KPRInitRegionEU(void);

void KPRInitQueue(KPRQueue* queue);
void KPRClearQueue(KPRQueue* queue);
void KPRSetMode(KPRQueue* queue, KPRMode mode);

u8 KPRPutChar(KPRQueue* queue, wchar_t inChar);
wchar_t KPRGetChar(KPRQueue* queue);
u8 KPRLookAhead(KPRQueue* queue, wchar_t* string, u32 maxSize);

static BOOL KPRProcessAltKeypad(KPRQueue* queue, wchar_t code);
static void KPRProcessDeadKeys(KPRQueue* queue);
static void KPRProcessRomaji(KPRQueue* queue);

#ifdef __cplusplus
}
#endif
#endif
