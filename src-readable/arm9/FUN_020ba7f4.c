// FUN_020ba7f4 - readable. matched: src/arm9/FUN_020ba7f4.c
/* Allocate aligned memory from the main heap under IRQ lock, updating low-water stats. */
#include <psz_engine_v4.h>

void *psz_alloc_aligned(unsigned int size, int align)
{
    u32 free_bytes;
    u32 max_block;
    OSIntrMode irq_state = OS_DisableInterrupts();
    void *block = NNS_FndAllocFromExpHeapEx(g_HeapArenaBlk.main_heap, size, align);

    HeapSys_QueryFreeStats(&free_bytes, &max_block, 0, 0);
    if (g_HeapMinFreeBytes > free_bytes) {
        g_HeapMinFreeBytes = free_bytes;
        g_HeapArenaBlk.min_free_blocks = max_block;
    }
    if (!block)
        OS_Terminate();
    OS_RestoreInterrupts(irq_state);
    return block;
}
