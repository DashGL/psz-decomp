// FUN_02068acc - readable. matched: src/arm9/FUN_02068acc.c
/* Start an asynchronous RTC calendar date read via ARM7 PXI command. */
#include <psz_nitro_arm_v2.h>

s32 RTC_GetDateAsync(RTCDate *date, RTCCallback callback, void *arg)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();

    if (g_RTCWork.lock_state) {
        OS_RestoreInterrupts(prev_irq);
        return RTC_RESULT_BUSY;
    }
    g_RTCWork.lock_state = 1;
    OS_RestoreInterrupts(prev_irq);

    g_RTCWork.sequence_kind = RTC_OP_GET_DATE;
    g_RTCWork.sequence_step = 0;
    g_RTCWork.buffer_ptr = date;
    g_RTCWork.callback = callback;
    g_RTCWork.callback_arg = arg;
    return RTC_RES_FROM_SEND(RTCi_ReadRawDateAsync());
}
