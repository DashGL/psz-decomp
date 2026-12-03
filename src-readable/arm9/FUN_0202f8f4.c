// FUN_0202f8f4 - readable. matched: src/arm9/FUN_0202f8f4.c
/* Zero-fill the configured WCM discovered access-point list buffer under interrupt lock. */
#include <psz_nns_arm_v2.h>

void WCM_ClearApList(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    WcmWork *work = WCMi_GetSystemWork();

    if (!work) {
        OS_RestoreInterrupts(saved_irq);
        return;
    }
    if (work->ap_list_buf && work->ap_list_size > 0)
        MI_CpuFill8(work->ap_list_buf, 0, work->ap_list_size);
    OS_RestoreInterrupts(saved_irq);
}
