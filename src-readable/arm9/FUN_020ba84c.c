// FUN_020ba84c - readable. matched: src/arm9/FUN_020ba84c.c
/* Free a pointer back to the primary ExpHeap with ARM9 interrupts disabled. */
#include <psz_engine.h>

void psz_free(void *ptr)
{
    OSIntrMode irq_mode = OS_DisableInterrupts();

    if (ptr)
        NNS_FndFreeToExpHeap(g_HeapMgr_D.primary_heap, ptr);
    OS_RestoreInterrupts(irq_mode);
}
