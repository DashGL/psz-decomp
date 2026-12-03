// FUN_0202fefc - readable. matched: src/arm9/FUN_0202fefc.c
/* Install the WCM DCF receive callback pointer under interrupt lock. */
#include <psz_nns_arm_v2.h>

void WCMi_SetDcfRecvCallback(WcmDcfRecvHook hook)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();

    g_WcmDcfStateRef.recv_hook = hook;
    OS_RestoreInterrupts(saved_irq);
}
