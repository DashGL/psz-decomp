// FUN_02067904 - readable. matched: src/arm9/FUN_02067904.c
/* Allocate a 32-byte-aligned block from an OS arena heap using first-fit search and optional tail splitting. */
#include "psz_arm_tail_v1.h"

void *OS_AllocFromHeap(int arena_id, int heap_id, int byte_size)
{
    At1OsHeapDesc *heap_desc;
    At1OsHeapBlock *block;
    int irq_state = AT1_OS_DisableInterrupts();
    int *arena = g_OsHeapArenaTable[arena_id];
    int remain;

    if (!arena) {
        AT1_OS_RestoreInterrupts(irq_state);
        return 0;
    }
    if (heap_id < 0)
        heap_id = arena[0];
    heap_desc = AT1_OS_HEAP_DESC(arena, heap_id);
    block = heap_desc->free_list;
    byte_size = (byte_size + OS_HEAP_ALIGN_ROUND) & ~OS_HEAP_ALIGN_MASK;
    for (; block; block = block->next)
        if (byte_size <= block->size)
            break;
    if (!block) {
        AT1_OS_RestoreInterrupts(irq_state);
        return 0;
    }
    remain = block->size - byte_size;
    if (AT1_U32(remain) < OS_HEAP_MIN_SPLIT_SIZE)
        heap_desc->free_list = OSi_HeapListRemove(heap_desc->free_list, block);
    else {
        At1OsHeapBlock *split = AT1_OS_HEAP_BLOCK_SPLIT(block, byte_size);
        block->size = byte_size;
        split->size = remain;
        split->prev = block->prev;
        split->next = block->next;
        if (split->next)
            split->next->prev = split;
        if (split->prev)
            split->prev->next = split;
        else
            heap_desc->free_list = split;
    }
    heap_desc->alloc_list = OSi_HeapListInsert(heap_desc->alloc_list, block);
    AT1_OS_RestoreInterrupts(irq_state);
    return AT1_OS_HEAP_BLOCK_PAYLOAD(block);
}
