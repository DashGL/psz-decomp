// FUN_02012240 - readable. matched: src/arm9/FUN_02012240.c
/* Compute the maximum aligned allocation size currently available in an expanded heap. */
#include <psz_sdk_arm_v3.h>

u32 NNS_FndGetAllocatableSizeForExpHeapEx(NnsV3FndExpHeap *heap, s32 alignment)
{
    u32 max_size;
    u32 min_offset;
    NnsV3FndExpMBlock *block;

    alignment = MSL_Abs(alignment);
    max_size = 0;
    min_offset = ~0u;
    for (block = heap->free_head; block; block = block->next) {
        u32 payload_addr = SDK_V3_U32(block + 1);
        u32 aligned_addr = ((alignment - 1) + payload_addr) & ~(alignment - 1);
        u32 block_end = block->block_size + payload_addr;
        if (aligned_addr < block_end) {
            u32 avail_size = block_end - aligned_addr;
            u32 pad_offset = aligned_addr - payload_addr;
            if (max_size < avail_size || (max_size == avail_size && min_offset > pad_offset)) {
                max_size = avail_size;
                min_offset = pad_offset;
            }
        }
    }
    return max_size;
}
