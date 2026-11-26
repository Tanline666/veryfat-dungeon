/**
 * @addtogroup rvl_os
 * @{
 */
#ifndef RVL_SDK_OS_PLAY_TIME_H
#define RVL_SDK_OS_PLAY_TIME_H
#include <types.h>

typedef struct ESTicketView ESTicketView;

#ifdef __cplusplus
extern "C" {
#endif

BOOL OSPlayTimeIsLimited(void);
void __OSInitPlayTime(void);
s32 __OSGetPlayTime(ESTicketView* ticketView, int* type, u32* playTime);
BOOL __OSWriteExpiredFlagIfSet(void);

#ifdef __cplusplus
}
#endif
#endif
/**@} */
