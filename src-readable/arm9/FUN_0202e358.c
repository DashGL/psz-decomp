// FUN_0202e358 - readable. matched: src/arm9/FUN_0202e358.c
/* Return the current WCM state-machine phase under interrupt lock, or NULL phase if uninitialized. */
#include <psz_nns_arm_v2.h>

s32 WCM_GetPhase(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    s32 phase = WCM_PHASE_NULL;

    if (g_WcmWorkPtr)
        phase = g_WcmWorkPtr->phase;
    OS_RestoreInterrupts(saved_irq);
    return phase;
}
