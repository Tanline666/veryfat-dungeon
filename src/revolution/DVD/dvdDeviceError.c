#include <revolution/DVD.h>
#include <revolution/OS.h>
#include <revolution/SC.h>

static u8 CheckBuffer[32] ALIGN(32);

static volatile BOOL lowDone = TRUE;
static volatile u32 lowIntType = 0;

static void lowCallback(u32 intType) {
    lowIntType = intType;
    lowDone = TRUE;
}

void __DVDShowDeviceErrorMessage(void);

BOOL __DVDCheckDevice(void) {
    u32 checkCode = 0x460A0000;
    u32 outOfRangeError = 0xFFFFFFFF;
    u32 reportKeyError = 0xFFFFFFFF;
    OSIOSRev iosRev;

    //! @~english If dev console is used, always pass
    //! @~japanese 開発用の本体を使ったら、常に合格
    if (OSGetPhysicalMem2Size() == 0x08000000) {
        return TRUE;
    }

    __OSGetIOSRev(&iosRev);
    if (iosRev.verMajor < 30 || iosRev.verMajor >= 254) {
        return TRUE;
    }

    if (OS_DEVICE_CHECK_CODE == 129) {
        checkCode = 0x7ED40000;
    }

    lowDone = FALSE;
    DVDLowUnencryptedRead((void*)CheckBuffer, 32, checkCode, lowCallback);
    while (!lowDone) {
        ;
    }
    switch (lowIntType) {
    case DVD_INTTYPE_DE: {
        break;
    }
    case DVD_INTTYPE_TC: {
        goto invalid;
        break;
    }
    default: {
        goto fatal;
        break;
    }
    }

    lowDone = FALSE;
    DVDLowRequestError(lowCallback);
    while (!lowDone) {
        ;
    }
    outOfRangeError = DVDLowGetImmBufferReg();
    switch (lowIntType) {
    case DVD_INTTYPE_TC: {
        if ((DVDLowGetImmBufferReg() & DVD_LOW_ERROR_STATUS_MASK) != NULL) {
            goto recover;
            break;
        }
        switch (DVDLowGetImmBufferReg() & DVD_LOW_ERROR_ERROR_MASK) {
        case DVD_LOW_ERROR_LBA_OUT_OF_RANGE: {
            break;
        }
        default: {
            goto invalid;
            break;
        }
        }
        break;
    }
    default: {
        goto fatal;
        break;
    }
    }

    lowDone = FALSE;
    DVDLowReportKey((DVDVideoReportKey*)CheckBuffer, 0x40000, 0, lowCallback);
    while (!lowDone) {
        ;
    }
    switch (lowIntType) {
    case DVD_INTTYPE_DE: {
        break;
    }
    case DVD_INTTYPE_TC: {
        goto invalid;
        break;
    }
    default: {
        goto fatal;
        break;
    }
    }

    lowDone = FALSE;
    DVDLowRequestError(lowCallback);
    while (!lowDone) {
        ;
    }
    reportKeyError = DVDLowGetImmBufferReg();
    switch (lowIntType) {
    case DVD_INTTYPE_TC: {
        if ((DVDLowGetImmBufferReg() & DVD_LOW_ERROR_STATUS_MASK) != NULL) {
            goto recover;
            break;
        }
        switch (DVDLowGetImmBufferReg() & DVD_LOW_ERROR_ERROR_MASK) {
        case DVD_LOW_ERROR_GAME_DISK:
        case DVD_LOW_ERROR_INVALID_COMMAND: {
            break;
        }
        default: {
            goto invalid;
            break;
        }
        }
        break;
    }
    default: {
        goto fatal;
        break;
    }
    }

    return TRUE;

invalid:
    __DVDShowDeviceErrorMessage();
    return FALSE;

recover:
    return FALSE;

fatal:
    __DVDShowFatalMessage();
    return FALSE;
}

// clang-format off
const char* const __DVDDeviceErrorMessage[] = {
    "\n\n\nエラーコード００１。\n"
    "不明なデバイスが見つかりました。",

    "\n\n\nError #001,\n"
    "unauthorized device has been detected.",

    "\n\n\nFehler #001:\n"
    "Es wurde eine unzul\xE4ssige Komponente\n"
    "entdeckt.",

    "\n\n\nErreur 001:\n"
    "un dispositif non autoris\xE9\x20""a\x20\xE9t\xE9\x20""d\xE9tect\xE9.",

    "\n\n\nError 001:\n"
    "Se ha detectado un dispositivo no\n"
    "autorizado.",

    "\n\n\nErrore #001:\n"
    "rilevato un dispositivo non autorizzato.",

    "\n\n\nFout #001:\n"
    "ongeoorloofd onderdeel gevonden."
};
// clang-format on

void __DVDShowDeviceErrorMessage(void) {
    const char* message;
    const char* const* messageList;
    GXColor bg = {0, 0, 0, 0};
    GXColor fg = {255, 255, 255, 0};

    if (SCGetLanguage() == SC_LANG_JP) {
        OSSetFontEncode(OS_FONT_ENCODE_SJIS);
    } else {
        OSSetFontEncode(OS_FONT_ENCODE_ANSI);
    }

    messageList = __DVDDeviceErrorMessage;

    if (SCGetLanguage() > SC_LANG_NL) {
        message = messageList[SC_LANG_EN];
    } else {
        message = messageList[SCGetLanguage()];
    }
    OSFatal(fg, bg, message);
}
