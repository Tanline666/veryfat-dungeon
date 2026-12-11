#include <revolution/DVD.h>
#include <revolution/ESP.h>
#include <revolution/OS.h>
#include <revolution/PAD.h>
#include <revolution/SC.h>
#include <revolution/VI.h>

#include <string.h>

static OSShutdownFunctionQueue ShutdownFunctionQueue;
static u32 bootThisDol = NULL;
volatile BOOL __OSIsReturnToIdle = FALSE;

void __OSRelaunchTitle(u32 resetCode);

static void KillThreads(void);

void OSRegisterShutdownFunction(OSShutdownFunctionInfo* info) {
    OSShutdownFunctionInfo* it;
    OSShutdownFunctionInfo* prev;
    OSShutdownFunctionInfo* tail;

    OS_DEFAULT_ASSERT(info->func, 373);

    for (it = ShutdownFunctionQueue.head; it != NULL && it->prio <= info->prio;
         it = it->next) {
        ;
    }

    if (it == NULL) {

        tail = ShutdownFunctionQueue.tail;
        if (tail == NULL) {
            ShutdownFunctionQueue.head = info;
        } else {
            ShutdownFunctionQueue.tail->next = info;
        }

        info->prev = tail;
        info->next = NULL;

        it = ShutdownFunctionQueue.head;
        ShutdownFunctionQueue.tail = info;
    } else {
        info->next = it;

        prev = it->prev;
        it->prev = info;
        info->prev = prev;

        if (prev == NULL) {
            ShutdownFunctionQueue.head = info;
        } else {
            prev->next = info;
        }
    }
}

BOOL __OSCallShutdownFunctions(u32 pass, u32 event) {
    OSShutdownFunctionInfo* iter;
    BOOL failure;
    u32 prio;

    prio = 0;
    failure = FALSE;

    for (iter = ShutdownFunctionQueue.head; iter != NULL; iter = iter->next) {
        if (failure && prio != iter->prio) {
            break;
        }

        failure |= !iter->func(pass, event);
        prio = iter->prio;
    }

    failure |= !__OSSyncSram();

    return !failure;
}

void __OSShutdownDevices(u32 event) {
    BOOL rc;
    BOOL padIntr;
    BOOL keepEnable;

    switch (event) {
    case OS_SD_EVENT_FATAL:
    case OS_SD_EVENT_RETURN_TO_MENU:
    case OS_SD_EVENT_LAUNCH_APP:
        keepEnable = FALSE;
        break;
    case OS_SD_EVENT_REBOOT:
    case OS_SD_EVENT_SHUTDOWN:
    case OS_SD_EVENT_IDLE:
    case OS_SD_EVENT_RESTART:
    default:
        keepEnable = TRUE;
        break;
    }

    __OSStopAudioSystem();

    if (!keepEnable) {
        padIntr = __PADDisableRecalibration(TRUE);
    }

    while (!__OSCallShutdownFunctions(FALSE, event)) {
        ;
    }

    while (!__OSSyncSram()) {
        ;
    }

    OSDisableInterrupts();
    rc = __OSCallShutdownFunctions(TRUE, event);
    OS_DEFAULT_ASSERT(rc, 491);
    LCDisable();

    if (!keepEnable) {
        __PADDisableRecalibration(padIntr);
    }

    KillThreads();
}

u8 __OSGetDiscState(u8 out) {
    u32 flags;

    if (__DVDGetCoverStatus() != DVD_COVER_CLOSED) {
        return 3;
    } else {
        if ((out == 1) && (__OSGetRTCFlags(&flags) && !flags)) {
            return 1;
        } else {
            return 2;
        }
    }
}

static void KillThreads(void) {
    OSThread* iter;
    OSThread* next;

    for (iter = OS_THREAD_QUEUE.head; iter != NULL; iter = next) {
        next = iter->nextActive;

        switch (iter->state) {
        case OS_THREAD_STATE_READY:
        case OS_THREAD_STATE_SLEEPING:
            OSCancelThread(iter);
            break;
        }
    }
}

void OSShutdownSystem(void) {
    SCIdleModeInfo idleMode;
    OSStateFlags stateFlags;
    OSIOSRev iosRev;

    memset(&idleMode, 0, sizeof(SCIdleModeInfo));
    SCInit();
    while (SCCheckStatus() == SC_STATUS_BUSY) {
        ;
    }
    SCGetIdleMode(&idleMode);

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    __DVDPrepareReset();
    __OSReadStateFlags(&stateFlags);

    stateFlags.discState = __OSGetDiscState(stateFlags.discState);
    if (idleMode.wc24 == TRUE) {
        stateFlags.BYTE_0x5 = 5;
    } else {
        stateFlags.BYTE_0x5 = 1;
    }

    __OSClearRTCFlags();
    __OSWriteStateFlags(&stateFlags);
    __OSGetIOSRev(&iosRev);

    if (idleMode.wc24 == TRUE) {
        __OSIsReturnToIdle = TRUE;
        OSDisableScheduler();
        __OSShutdownDevices(OS_SD_EVENT_RETURN_TO_MENU);
        OSEnableScheduler();
        __OSLaunchMenu();
    } else {
        OSDisableScheduler();
        __OSShutdownDevices(OS_SD_EVENT_SHUTDOWN);
        __OSShutdownToSBY();
    }
}

void OSRestart(u32 resetCode) {
    u8 type;

    type = OSGetAppType();

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();

    if (type == OS_APP_TYPE_CHANNEL) {
        OSDisableScheduler();
        __OSShutdownDevices(OS_SD_EVENT_RESTART);
        OSEnableScheduler();

        __OSRelaunchTitle(resetCode);
    } else if (type == OS_APP_TYPE_DVD) {
        OSDisableScheduler();
        __OSShutdownDevices(OS_SD_EVENT_RESTART);
        OSEnableScheduler();

        __OSReboot(resetCode, bootThisDol);
    }

    {
        OSDisableScheduler();
        __OSShutdownDevices(OS_SD_EVENT_REBOOT);
        __OSHotResetForError();
    }
}

static void __OSReturnToMenu(u8 menuMode) {
    OSStateFlags state;
    s32 rc;
    ESTicketView* tik = NULL;

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    __DVDPrepareReset();

    __OSReadStateFlags(&state);
    state.discState = __OSGetDiscState(state.discState);
    state.BYTE_0x5 = 3;
    state.menuMode = menuMode;
    __OSClearRTCFlags();
    __OSWriteStateFlags(&state);

    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812f0000);

    rc = ESP_InitLib();
    if (rc != 0) {
        __OSReturnToMenuForError();
    }

    tik = (ESTicketView*)OSAllocFromMEM1ArenaLo(
        ROUND_UP(sizeof(ESTicketView), 32), 32);
    if (tik == NULL) {
        __OSReturnToMenuForError();
    }

    memset(tik, NULL, ROUND_UP(sizeof(ESTicketView), 32));

    rc = ESP_DiGetTicketView(NULL, tik);
    if (rc == 0) {
        if (OSPlayTimeIsLimited()) {
            int type = 0;
            u32 remain = 0xFFFFFFFF;

            __OSGetPlayTime(tik, &type, &remain);
            if (remain == NULL) {
                __OSWriteExpiredFlagIfSet();
            }
        }
    }

    OSDisableScheduler();
    __OSShutdownDevices(OS_SD_EVENT_RETURN_TO_MENU);
    OSEnableScheduler();

    __OSLaunchMenu();
    OSDisableScheduler();
    __VISetRGBModeImm();
    __OSHotResetForError();
}

void OSReturnToMenu(void) {
    __OSReturnToMenu(0);

    // clang-format off
#line 895
    OS_ERROR("OSReturnToMenu(): Falied to boot system menu.\n");
    // clang-format on
}

void OSReturnToDataManager(void) {
    __OSReturnToMenu(MENU_MODE_DATA_MANAGER);

#line 913
    OS_ERROR("OSReturnToDataManager(): Falied to boot system menu.\n");
}

void OSReturnToSetting(u8 setting) {
    char* url;

    switch (setting) {
    case OS_SETTING_CALENDAR: {
        url = "Calendar/Calendar_index.html";
        break;
    }
    case OS_SETTING_DISPLAY: {
        url = "Display/Display_index.html";
        break;
    }
    case OS_SETTING_SOUND: {
        url = "Sound/Sound_index.html";
        break;
    }
    case OS_SETTING_PARENTAL: {
        url = "Parental_Control/Parental_Control_index.html";
        break;
    }
    case OS_SETTING_INTERNET: {
        url = "Internet/Internet_index.html";
        break;
    }
    case OS_SETTING_WC24: {
        url = "WiiConnect24/Wiiconnect24_index.html";
        break;
    }
    case OS_SETTING_UPDATE: {
        url = "Update/Update_index.html";
        break;
    }
    default: {
        OSReport("OSReturnToSetting(): You can't specify %d.  \n", setting);
#line 971
        OS_ERROR("");
    }
    }

    __OSReturnToMenul(1, url, NULL);
}

void __OSReturnToMenuForError(void) {
    OSStateFlags state;

    __OSReadStateFlags(&state);
    state.discState = 2;
    state.BYTE_0x5 = 3;
    __OSClearRTCFlags();
    __OSWriteStateFlags(&state);

    __OSLaunchMenu();

    //! Halt if menu not reached
    OSDisableScheduler();
    __VISetRGBModeImm();
    __OSHotResetForError();

#line 1010
    OS_ERROR("__OSReturnToMenu(): Falied to boot system menu.\n");
}

void __OSHotResetForError(void) {
    if (__OSInNandBoot || __OSInReboot) {
        __OSInitSTM();
    }
    __OSHotReset();

    //! __OSHotReset() should not return. Halt if it does
    //! @bug typo
#line 1034
    OS_ERROR("__OSHotReset(): Falied to reset system.\n");
}

u32 OSGetResetCode(void) {
    if (__OSRebootParams.WORD_0x0 != 0) {
        return __OSRebootParams.WORD_0x4 | 0x80000000;
    }

    return PI_HW_REGS[PI_RESET] >> 3;
}

void OSResetSystem(u32 arg0, u32 arg1, u32 arg2) {
#pragma unused(arg0)
#pragma unused(arg1)
#pragma unused(arg2)

    // clang-format off
#line 1185
    OS_ERROR("OSResetSystem() is obsoleted. It doesn't work any longer.\n");
    // clang-format on
}

DECOMP_FORCEACTIVE(OSReset_c, "OSSetBootDol() is obsoleted. It doesn't work any longer.\n");
