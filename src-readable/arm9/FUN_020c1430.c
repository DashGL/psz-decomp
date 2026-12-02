// FUN_020c1430 - readable. matched: src/arm9/FUN_020c1430.c
/* Secondary virtual-slot deallocator that frees a non-null block to the ExpHeap under IRQ lock. */
#include <psz_engine_v3.h>

void ExpHeapWrap_FreeSecondary(ExpHeapWrapper *wrap, void *block)
{
    OSIntrMode irq_state;

    if (!block)
        return;
    irq_state = OS_DisableInterrupts();
    NNS_FndFreeToExpHeap(wrap->heap_handle, block);
    OS_RestoreInterrupts(irq_state);
}
