// FUN_0202fa1c - readable. matched: src/arm9/FUN_0202fa1c.c
/* Return a pointer to the WMBssDesc payload for the AP list entry matching index under IRQ lock. */
#include <psz_nns_arm_v2.h>

void *WCM_PointApList(s32 index)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    WcmApListNode *node;

    if (!WCMi_GetSystemWork()) {
        OS_RestoreInterrupts(saved_irq);
        return 0;
    }
    node = WCMi_FindApListByIndex(index);
    if (!node) {
        OS_RestoreInterrupts(saved_irq);
        return 0;
    }
    OS_RestoreInterrupts(saved_irq);
    return node->bss_desc;
}
