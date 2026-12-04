/**
 * @addtogroup rvl_axfx
 * @{
 */
#ifndef RVL_SDK_AXFX_DELAY_EXP_H
#define RVL_SDK_AXFX_DELAY_EXP_H

#include <types.h>

#include <revolution/AXFX/AXFXCommon.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct AXFX_DELAY_EXP {
    s32* lineL;
    s32* lineR;
    s32* lineS;
    u32 curPos;
    u32 length;
    u32 maxLength;
    s32 feedbackGain;
    s32 lastLpfOut[3];
    s32 lpfCoef;
    s32 outGainCalc;
    s32 sendGainCalc;
    u32 active;

    f32 maxDelay;
    f32 delay;
    f32 feedback;
    f32 lpf;

    AXFX_BUS* busIn;
    AXFX_BUS* busOut;
    f32 outGain;
    f32 sendGain;

} AXFX_DELAY_EXP;

s32 AXFXDelayExpGetMemSize(AXFX_DELAY_EXP* delay);
BOOL AXFXDelayExpInit(AXFX_DELAY_EXP* delay);
void AXFXDelayExpShutdown(AXFX_DELAY_EXP* delay);
BOOL AXFXDelayExpSettings(AXFX_DELAY_EXP* delay);
BOOL AXFXDelayExpSettingsUpdate(AXFX_DELAY_EXP* delay);
void AXFXDelayExpCallback(AXFX_BUFFERUPDATE* bufferUpdate,
                          AXFX_DELAY_EXP* delay);

#ifdef __cplusplus
}
#endif
#endif
/**@} */
