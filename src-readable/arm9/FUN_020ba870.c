// FUN_020ba870 - readable. matched: src/arm9/FUN_020ba870.c
/* Free a pointer back to the secondary ExpHeap with ARM9 interrupts disabled. */
#include <psz_engine.h>

void HeapMgr_FreeSecondary(void *ptr)
{
    OSIntrMode irq_mode = OS_DisableInterrupts();

    if (ptr)
        NNS_FndFreeToExpHeap(g_HeapMgr_D.secondary_heap, ptr);
    OS_RestoreInterrupts(irq_mode);
}
