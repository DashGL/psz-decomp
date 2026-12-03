// FUN_02011d20 - readable. matched: src/arm9/FUN_02011d20.c
/* Create a NitroSystem Foundation expanded heap ('EXPH') with a single initial free memory block. */
#include <psz_sdk_arm_v3.h>

NnsV3FndExpHeap *NNS_FndCreateExpHeapEx(NnsV3FndExpHeap *heap, u32 heap_end, u32 opt_flag)
{
    u32 region[2];
    NnsV3FndExpMBlock *free_block;

    NNS_V3_FND_INIT_HEAP_HEAD_U32(&heap->head, NNS_V3_FND_EXP_HEAP_SIG, &heap->payload_start, heap_end, opt_flag);
    heap->group_id = 0;
    NNS_V3_EXP_HEAP_CLEAR_OPT(heap);
    heap->alloc_mode = 0;
    region[0] = heap->head.heap_start;
    region[1] = heap->head.heap_end;
    free_block = NNSi_FndInitExpMBlock(region, NNS_V3_FND_FREE_BLOCK_SIG);
    heap->free_head = free_block;
    heap->free_tail = free_block;
    heap->used_head = 0;
    heap->used_tail = 0;
    return heap;
}
