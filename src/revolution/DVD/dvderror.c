#include <revolution/DVD.h>
#include <revolution/NAND.h>

static BOOL ExistFlag = FALSE;

static NANDFileInfo NandInfo;
static NANDCommandBlock NandCb;

DVDErrorInfo __ErrorInfo ALIGN(32);
static DVDErrorInfo __FirstErrorInfo ALIGN(32);
static DVDErrorCallback Callback;
static u32 NextOffset;

static void cbForNandClose(s32 result, NANDCommandBlock* block) {
#pragma unused(block)

    if (Callback != NULL) {
        Callback(result == NAND_RESULT_OK ? 1 : 2, 0);
    }
}

static void cbForNandWrite(s32 result, NANDCommandBlock* block) {
#pragma unused(result)
#pragma unused(block)

    if (NANDCloseAsync(&NandInfo, cbForNandClose, &NandCb) != NAND_RESULT_OK) {
        // Must call callback function manually
        cbForNandClose(-1, NULL);
    }
}

static void cbForNandSeek(s32 result, NANDCommandBlock* block) {
#pragma unused(block)
    if (result == sizeof(DVDErrorInfo) * (1 + NextOffset)) {
        if (!NextOffset) {
            __ErrorInfo.next = (1 + NextOffset) % 7;
        }

        DCFlushRange((void*)&__ErrorInfo, sizeof(__ErrorInfo));
        if (NANDWriteAsync(&NandInfo, (void*)&__ErrorInfo, sizeof(__ErrorInfo),
                           cbForNandWrite, &NandCb) != NAND_RESULT_OK) {
            cbForNandWrite(-1, NULL);
        }
    } else {
        if (Callback) {
            Callback(DVD_INTTYPE_DE, NULL);
        }
    }
}

static void cbForNandWrite0(s32 result, NANDCommandBlock* block) {
#pragma unused(block)
    if (result == sizeof(__FirstErrorInfo)) {
        if (NANDSeekAsync(
                &NandInfo, (s32)(sizeof(DVDErrorInfo) * (1 + NextOffset)),
                NAND_SEEK_BEG, cbForNandSeek, &NandCb) != NAND_RESULT_OK) {
            cbForNandSeek(-1, NULL);
        }
    } else {
        if (Callback) {
            Callback(DVD_INTTYPE_DE, NULL);
        }
    }
}

static void cbForNandSeek2(s32 result, NANDCommandBlock* block) {
#pragma unused(block)
    if (result == sizeof(DVDErrorInfo)) {
        __FirstErrorInfo.next = (__FirstErrorInfo.next + 1) % 7;
        if (NANDWriteAsync(&NandInfo, (void*)&__FirstErrorInfo,
                           sizeof(__FirstErrorInfo), cbForNandWrite0,
                           &NandCb) != NAND_RESULT_OK) {
            cbForNandWrite0(-1, NULL);
        }
    } else {
        if (Callback) {
            Callback(DVD_INTTYPE_DE, NULL);
        }
    }
}

static void cbForNandRead(s32 result, NANDCommandBlock* block) {
#pragma unused(block)
    if (result == sizeof(DVDErrorInfo)) {
        NextOffset = __FirstErrorInfo.next;

        if (NANDSeekAsync(&NandInfo, sizeof(DVDErrorInfo), NAND_SEEK_BEG,
                          cbForNandSeek2, &NandCb) != NAND_RESULT_OK) {
            cbForNandSeek2(-1, NULL);
        }
    } else {
        __ErrorInfo.next = 1;
        if (NANDWriteAsync(&NandInfo, (void*)&__ErrorInfo, sizeof(__ErrorInfo),
                           cbForNandWrite, &NandCb) != NAND_RESULT_OK) {
            cbForNandWrite(-1, NULL);
        }
    }
}

static void cbForNandSeek0(s32 result, NANDCommandBlock* block) {
#pragma unused(block)
    if (result == 0) {
        NextOffset = 0;
        __ErrorInfo.next = 1;
        if (NANDWriteAsync(&NandInfo, (void*)&__FirstErrorInfo,
                           sizeof(__FirstErrorInfo), cbForNandWrite0,
                           &NandCb) != NAND_RESULT_OK) {
            cbForNandWrite0(-1, NULL);
        }
    } else {
        if (Callback) {
            Callback(DVD_INTTYPE_DE, NULL);
        }
    }
}

static void cbForNandSeek1(s32 result, NANDCommandBlock* block) {
#pragma unused(block)
    if (result == sizeof(DVDErrorInfo)) {
        if (NANDReadAsync(&NandInfo, (void*)&__FirstErrorInfo,
                          sizeof(__FirstErrorInfo), cbForNandRead,
                          &NandCb) != NAND_RESULT_OK) {
            cbForNandRead(-1, NULL);
        }
    } else {
        if (NANDSeekAsync(&NandInfo, 0, NAND_SEEK_BEG, cbForNandSeek0,
                          &NandCb) != NAND_RESULT_OK) {
            cbForNandSeek0(-1, NULL);
        }
    }
}

static void cbForNandOpen(s32 result, NANDCommandBlock* block) {
#pragma unused(block)

    if (result == NAND_RESULT_OK) {
        if (ExistFlag) {
            if (NANDSeekAsync(&NandInfo, sizeof(DVDErrorInfo), NAND_SEEK_BEG,
                              cbForNandSeek1, &NandCb) != NAND_RESULT_OK) {
                cbForNandSeek1(-1, NULL);
            }
        } else {
            NextOffset = 0;
            __ErrorInfo.next = 1;
            if (NANDWriteAsync(&NandInfo, (void*)&__FirstErrorInfo,
                               sizeof(__FirstErrorInfo), cbForNandWrite0,
                               &NandCb) != NAND_RESULT_OK) {
                cbForNandWrite0(-1, NULL);
            }
        }
    } else {
        if (Callback)
            Callback(DVD_INTTYPE_DE, NULL);
    }
}

static void cbForNandCreate(s32 result, NANDCommandBlock* block) {
#pragma unused(block)

    if (result == NAND_RESULT_OK || result == NAND_RESULT_EXISTS) {
        if (result == NAND_RESULT_EXISTS) {
            ExistFlag = TRUE;
        }
        if (NANDPrivateOpenAsync("/shared2/test2/dvderror.dat", &NandInfo,
                                 NAND_ACCESS_RW, cbForNandOpen,
                                 &NandCb) != NAND_RESULT_OK) {
            // Must call callback function manually
            cbForNandOpen(-1, NULL);
        }
    } else if (Callback != NULL) {
        Callback(2, 0);
    }
}

static void cbForNandCreateDir(s32 result, NANDCommandBlock* block) {
#pragma unused(block)

    if (result == NAND_RESULT_OK || result == NAND_RESULT_EXISTS) {
        if (NANDPrivateCreateAsync("/shared2/test2/dvderror.dat",
                                   NAND_PERM_RWALL, 0, cbForNandCreate,
                                   &NandCb) != NAND_RESULT_OK) {
            // Must call callback function manually
            cbForNandCreate(-1, NULL);
        }
    } else if (Callback != NULL) {
        Callback(2, 0);
    }
}

static void cbForPrepareControlRegister(u32 intType) {
    if (intType == 1) {
        __ErrorInfo.dicr = DVDLowGetControlRegister();
    } else {
        __ErrorInfo.dicr = -1;
    }

    if (NANDPrivateCreateDirAsync("/shared2/test2", NAND_PERM_RWALL, 0,
                                  cbForNandCreateDir,
                                  &NandCb) != NAND_RESULT_OK) {
        if (Callback) {
            Callback(2, 0);
        }
    }
}

static void cbForPrepareStatusRegister(u32 intType) {
    if (intType == 1) {
        __ErrorInfo.disr = DVDLowGetStatusRegister();
    } else {
        __ErrorInfo.disr = -1;
    }

    if (DVDLowPrepareControlRegister(cbForPrepareControlRegister) == 0) {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

void __DVDStoreErrorCode(u32 error, DVDErrorCallback callback) {
    __ErrorInfo.error = error;
    __ErrorInfo.sec = OS_TICKS_TO_SEC(OSGetTime());
    Callback = callback;
    DVDLowPrepareStatusRegister(cbForPrepareStatusRegister);
}
