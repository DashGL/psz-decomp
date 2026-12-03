// FUN_02067a0c - readable. matched: src/arm9/FUN_02067a0c.c
/* Free an allocated block back to the specified arena heap's coalescing free list. */
#include "psz_nitro_arm_v5.h"

void OS_FreeToHeap(s32 arena_id, s32 heap_handle, void *ptr)
{
    OSHeapDescriptor *heap_desc;
    OSHeapCell *cell_hdr;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    OSHeapInfo *heap_info = g_OsHeapInfoTable[arena_id];
    if (heap_handle < 0)
        heap_handle = heap_info->current_heap;
    heap_desc = &heap_info->heap_array[heap_handle];
    cell_hdr = N5_PTR_SUB(ptr, OS_HEAP_CELL_HDR_BYTES);
    heap_desc->allocated_list = OSi_ExtractCellFromList(heap_desc->allocated_list, cell_hdr);
    heap_desc->free_list = OSi_InsertCellToFreeList(heap_desc->free_list, cell_hdr);
    OS_RestoreInterrupts(prev_irq);
}
