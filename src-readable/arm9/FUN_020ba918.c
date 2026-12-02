// FUN_020ba918 - readable. matched: src/arm9/FUN_020ba918.c
/* Allocate a 16-byte aligned block from the small heap with interrupts disabled. */
#include <psz_engine_v4.h>

void *HeapSys_AllocSmall(u32 size)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    void *block = NNS_FndAllocFromExpHeapEx(g_HeapArena.small_heap, size, HEAP_DEFAULT_ALIGN);

    OS_RestoreInterrupts(irq_state);
    return block;
}
