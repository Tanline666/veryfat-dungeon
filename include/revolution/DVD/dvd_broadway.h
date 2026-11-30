#ifndef RVL_SDK_DVD_BROADWAY_H
#define RVL_SDK_DVD_BROADWAY_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

#define DVD_LOW_OFFSET(x) ((x) >> 2)
#define DVD_LOW_SPEED(x) (((x) & 3) << 16)

// Forward declarations
typedef struct DVDDiskID DVDDiskID;
typedef struct DVDDriveInfo DVDDriveInfo;
typedef struct DVDVideoReportKey DVDVideoReportKey;
typedef struct ESPTicket ESPTicket;
typedef struct ESPTmd ESPTmd;
typedef struct OSAlarm OSAlarm;

/**
 * @~english @brief Low-level DVD interrupts.
 * @~japanese @brief DVDの低位割り込み。
 */
typedef enum {
    DVD_INTTYPE_TC = (1 << 0),   //!< Timer counter
    DVD_INTTYPE_DE = (1 << 1),   //!< Drive error
    DVD_INTTYPE_CVR = (1 << 2),  //!< DVD cover
    DVD_INTTYPE_BR = (1 << 3),   //!< Break requested
    DVD_INTTYPE_TIME = (1 << 4), //!< Time out
    DVD_INTTYPE_SERR = (1 << 5), //!< Security error
    DVD_INTTYPE_VERR = (1 << 6), //!< Verify error
    DVD_INTTYPE_ARGS = (1 << 7), //!< Bad arguments
} DVDLowIntType;

// DICVR - DI Cover Register (via DVDLowGetCoverRegister)
#define DVD_DICVR_CVR (1 << 0)
#define DVD_DICVR_CVRINTMASK (1 << 1)
#define DVD_DICVR_CVRINT (1 << 2)

typedef void (*DVDLowCallback)(u32 intType);

#define DVD_LOW_ERROR_STATUS_MASK 0xFF000000
#define DVD_LOW_ERROR_ERROR_MASK 0x00FFFFFF

enum DVDLowError {
    DVD_LOW_ERROR_OK,

    DVD_LOW_ERROR_COVER_OPEN_NO_DISK = 0x23A00,
    DVD_LOW_ERROR_COVER_CLOSED = 0x62800,

    DVD_LOW_ERROR_UNRECOVERABLE_READ = 0x31100,
    DVD_LOW_ERROR_INVALID_COMMAND = 0x52000,
    DVD_LOW_ERROR_NO_SET_AUDIO_BUFFER = 0x52001,
    DVD_LOW_ERROR_LBA_OUT_OF_RANGE = 0x52100,

    DVD_LOW_ERROR_GAME_DISK = 0x53100,
};

BOOL DVDLowInit(void);
BOOL DVDLowReadDiskID(DVDDiskID* out, DVDLowCallback callback);
BOOL DVDLowOpenPartition(u32 offset, const ESPTicket* ticket, u32 certsSize,
                         const void* certs, ESPTmd* tmd,
                         DVDLowCallback callback);
BOOL DVDLowClosePartition(DVDLowCallback callback);
BOOL DVDLowUnencryptedRead(void* dst, u32 size, u32 offset,
                           DVDLowCallback callback);
BOOL DVDLowStopMotor(BOOL eject, BOOL kill, DVDLowCallback callback);
BOOL DVDLowInquiry(DVDDriveInfo* out, DVDLowCallback callback);
BOOL DVDLowRequestError(DVDLowCallback callback);
BOOL DVDLowSetSpinupFlag(BOOL enable);
BOOL DVDLowReset(DVDLowCallback callback);
BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback);
BOOL DVDLowReportKey(DVDVideoReportKey* key, u32 format, u32 sec,
                     DVDLowCallback callback);
BOOL DVDLowSetMaximumRotation(u32 speed, DVDLowCallback callback);
BOOL DVDLowRead(void* dst, u32 size, u32 offset, DVDLowCallback callback);
BOOL DVDLowSeek(u32 offset, DVDLowCallback callback);
u32 DVDLowGetCoverRegister(void);
BOOL DVDLowPrepareCoverRegister(DVDLowCallback callback);
u32 DVDLowGetStatusRegister(void);
BOOL DVDLowPrepareStatusRegister(DVDLowCallback callback);
u32 DVDLowGetControlRegister(void);
BOOL DVDLowPrepareControlRegister(DVDLowCallback callback);
u32 DVDLowGetImmBufferReg(void);
BOOL DVDLowUnmaskStatusInterrupts(void);
BOOL DVDLowMaskCoverInterrupt(void);
BOOL DVDLowClearCoverInterrupt(DVDLowCallback callback);
BOOL __DVDLowTestAlarm(const OSAlarm* alarm);

#ifdef __cplusplus
}
#endif
#endif
