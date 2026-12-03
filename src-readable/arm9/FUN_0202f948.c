// FUN_0202f948 - readable. matched: src/arm9/FUN_0202f948.c
/* Return the number of discovered access points stored in the WCM AP list under interrupt lock. */
#include <psz_nns_arm_v2.h>

s32 WCM_CountApList(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    WcmWork *work = WCMi_GetSystemWork();
    s32 ap_count = 0;

    if (!work) {
        OS_RestoreInterrupts(saved_irq);
        return 0;
    }
    if (work->ap_list_buf && NNS2_U32(work->ap_list_size) > WCM_APLIST_HEADER_BYTES)
        ap_count = work->ap_list_buf->count;
    OS_RestoreInterrupts(saved_irq);
    return ap_count;
}
