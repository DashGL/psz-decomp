// FUN_02068a60 - readable. matched: src/arm9/FUN_02068a60.c
/* Initialize Real-Time Clock work state, wait for ARM7 PXI readiness, and register the callback. */
#include "psz_nitro_arm_v5.h"

void RTC_Init(void)
{
    if (g_RtcWork.initialized)
        return;
    g_RtcWork.initialized = 1;
    g_RtcWork.locked = 0;
    g_RtcWork.callback = 0;
    g_RtcWork.alarm_callback = 0;
    g_RtcWork.date_out = 0;
    g_RtcWork.time_out = 0;
    PXI_Init();
    do {
    } while (!PXI_IsCallbackReady(RTC_PXI_TAG, 1));
    PXI_SetFifoRecvCallback(RTC_PXI_TAG, N5_FN_PTR(RTCi_CommonCallback));
}
