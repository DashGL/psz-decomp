// FUN_020212e0 - readable. matched: src/arm9/FUN_020212e0.c
/* Request CPS RX thread shutdown if still running and report whether it has terminated. */
#include "psz_nns_arm_v3.h"

s32 CPS_TryCleanup(void)
{
    OSIntrMode irq = OS_DisableInterrupts();
    s32 terminated = OS_IsThreadTerminated(g_CpsRxThread);

    if (!terminated && !g_CpsState.cleanup_requested) {
        g_CpsState.cleanup_requested = 1;
        OS_WakeupThreadDirect(g_CpsRxThread);
    }
    OS_RestoreInterrupts(irq);
    return terminated;
}
