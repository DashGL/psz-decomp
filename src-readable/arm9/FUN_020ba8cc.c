// FUN_020ba8cc - readable. matched: src/arm9/FUN_020ba8cc.c
/* Query primary ExpHeap free size, max 16-byte-aligned alloc, base address, and total size. */
#include <psz_engine.h>

void HeapMgr_GetMemoryStats(s32 *out_free, s32 *out_max_alloc, s32 *out_base, s32 *out_total)
{
    OSIntrMode irq_mode = OS_DisableInterrupts();

    if (out_base)
        *out_base = g_HeapBaseAddr;
    if (out_total)
        *out_total = g_HeapMgr_D.total_size;
    *out_free = NNS_FndGetTotalFreeSize(g_HeapMgr_D.primary_heap);
    *out_max_alloc = NNS_FndGetAllocatableSize(g_HeapMgr_D.primary_heap, HEAP_DEFAULT_ALIGN);
    OS_RestoreInterrupts(irq_mode);
}
