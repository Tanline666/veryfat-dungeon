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

invalid:
    __DVDShowDeviceErrorMessage();
    return FALSE;

fatal:
    __DVDShowFatalMessage();
    return FALSE;
}
