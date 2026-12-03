// FUN_0202f9a0 - readable. matched: src/arm9/FUN_0202f9a0.c
/* Lock or unlock updates to the WCM AP list and return the previous lock state under IRQ lock. */
#include <psz_nns_arm_v2.h>

s32 WCM_LockApList(s32 lock_mode)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    WcmWork *work = WCMi_GetSystemWork();

    if (!work) {
        OS_RestoreInterrupts(saved_irq);
        return 0;
    }
    if (lock_mode) {
        lock_mode = NNS2_WCM_FLAG_TO_BOOL(work->ap_list_locked);
        work->ap_list_locked = 1;
    } else {
        lock_mode = NNS2_WCM_FLAG_TO_BOOL(work->ap_list_locked);
        work->ap_list_locked = 0;
    }
    OS_RestoreInterrupts(saved_irq);
    return lock_mode;
}
