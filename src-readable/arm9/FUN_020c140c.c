// FUN_020c140c - readable. matched: src/arm9/FUN_020c140c.c
/* Secondary virtual-slot allocator that delegates to NNS_FndAllocFromExpHeapEx under IRQ lock. */
#include <psz_engine_v3.h>

void *ExpHeapWrap_AllocSecondary(ExpHeapWrapper *wrap, s32 size, s32 align)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    void *block = NNS_FndAllocFromExpHeapEx(wrap->heap_handle, size, align);
    OS_RestoreInterrupts(irq_state);
    return block;
}
