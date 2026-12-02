// FUN_020c13c8 - readable. matched: src/arm9/FUN_020c13c8.c
/* Allocate an aligned block from the wrapped ExpHeap with interrupts disabled. */
#include <psz_engine_v3.h>

void *ExpHeapWrap_Alloc(ExpHeapWrapper *wrap, s32 size, s32 align)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    void *block = NNS_FndAllocFromExpHeapEx(wrap->heap_handle, size, align);
    OS_RestoreInterrupts(irq_state);
    return block;
}
