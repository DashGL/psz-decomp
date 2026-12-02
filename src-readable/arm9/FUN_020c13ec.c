// FUN_020c13ec - readable. matched: src/arm9/FUN_020c13ec.c
/* Free a non-null block back to the wrapped ExpHeap with interrupts disabled. */
#include <psz_engine_v3.h>

void ExpHeapWrap_Free(ExpHeapWrapper *wrap, void *block)
{
    OSIntrMode irq_state;

    if (!block)
        return;
    irq_state = OS_DisableInterrupts();
    NNS_FndFreeToExpHeap(wrap->heap_handle, block);
    OS_RestoreInterrupts(irq_state);
}
