// FUN_0202dd84 - readable. matched: src/arm9/FUN_0202dd84.c
/* Request asynchronous termination of an active WCM AP search under IRQ lock. */
#include "psz_nns_arm_v3.h"

s32 WCM_EndSearchAsync(void)
{
    OSIntrMode irq = OS_DisableInterrupts();
    WcmWork3 *work = g_WcmWorkV3;

    if (!work) {
        OS_RestoreInterrupts(irq);
        return WCM_RES_FAILURE;
    }
    switch (work->phase) {
    case WCM_PHASE_SEARCHING:
        WCMi_SetPhase(WCM_PHASE_SEARCH_STOPPING);
        g_WcmWorkV3->notify_id = WCM_NOTIFY_END_SEARCH;
        break;
    case WCM_PHASE_SEARCH_STOPPING:
        OS_RestoreInterrupts(irq);
        return WCM_RES_PROGRESS;
    case WCM_PHASE_IDLE:
        OS_RestoreInterrupts(irq);
        return WCM_RES_SUCCESS;
    default:
        OS_RestoreInterrupts(irq);
        return WCM_RES_FAILURE;
    }
    OS_RestoreInterrupts(irq);
    return WCM_RES_ACCEPT;
}
