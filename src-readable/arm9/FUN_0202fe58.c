// FUN_0202fe58 - readable. matched: src/arm9/FUN_0202fe58.c
/* Return the connected AP's BSS descriptor when in DCF phase without a pending reset. */
#include <psz_nns_arm_v2.h>

void *WCMi_GetConnectedBssDesc(void)
{
    void *bss_ptr = 0;
    WcmWork *work = WCMi_GetSystemWork();
    OSIntrMode saved_irq = OS_DisableInterrupts();

    if (work && work->phase == WCM_PHASE_DCF && !work->reset_requested)
        bss_ptr = work->bss_desc;
    OS_RestoreInterrupts(saved_irq);
    return bss_ptr;
}
