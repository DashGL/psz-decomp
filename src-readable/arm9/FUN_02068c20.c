// FUN_02068c20 - readable. matched: src/arm9/FUN_02068c20.c
/* Acquire the RTC request lock and start an asynchronous read of the current date and time. */
#include "psz_nitro_arm_v5.h"

s32 RTC_GetDateTimeAsync(void *date, void *time, void *callback, void *arg)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (g_RtcWork.locked) {
        OS_RestoreInterrupts(prev_irq);
        return RTC_RESULT_BUSY;
    }
    g_RtcWork.locked = 1;
    OS_RestoreInterrupts(prev_irq);
    g_RtcWork.sequence = RTC_SEQ_GET_DATETIME;
    g_RtcWork.index = 0;
    g_RtcWork.date_out = date;
    g_RtcWork.time_out = time;
    g_RtcWork.callback = callback;
    g_RtcWork.cb_arg = arg;
    return RTCi_ReadRawDateTimeAsync() ? RTC_RESULT_SUCCESS : RTC_RESULT_SEND_ERROR;
}
