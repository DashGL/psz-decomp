// FUN_0202d8a0 - readable. matched: src/arm9/FUN_0202d8a0.c
/* Shut down the WCM library when idle in WAIT phase and clear its work pointer under IRQ lock. */
#include <psz_nns_arm_v2.h>

s32 WCM_Finish(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    WcmWork **work_slot = &g_WcmWork;
    WcmWork *work = *work_slot;

    if (!work) {
        OS_RestoreInterrupts(saved_irq);
        return WCM_RESULT_FAILURE;
    }
    if (work->phase != WCM_PHASE_WAIT) {
        OS_RestoreInterrupts(saved_irq);
        return WCM_RESULT_FAILURE;
    }
    *work_slot = 0;
    OS_RestoreInterrupts(saved_irq);
    return WCM_RESULT_SUCCESS;
}
