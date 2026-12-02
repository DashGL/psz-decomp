// FUN_0201256c - readable. matched: src/arm9/FUN_0201256c.c
/* Allocate one fixed-size block from a unit heap and zero-fill it if zero-clear is enabled. */
#include <psz_sdk_arm.h>

void *NNS_FndAllocFromUnitHeap(NnsFndUnitHeapHeadView *unit_heap)
{
    void *mem_block = SDK_ARM_UNIT_POP(&unit_heap->free_list);

    if (mem_block) {
        u32 blk_size = unit_heap->unit_size;
        if (SDK_ARM_UNIT_GET_OPT(unit_heap) & NNS_FND_HEAP_OPT_ZERO_CLEAR)
            SDK_ARM_MI_FILL_FAST(0, mem_block, blk_size);
    }
    return mem_block;
}
