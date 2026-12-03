// FUN_020121dc - readable. matched: src/arm9/FUN_020121dc.c
/* Free an allocated memory block from a NitroSystem expanded heap and recycle its address range. */
#include <psz_sdk_arm_v2.h>

u32 NNS_FndFreeToExpHeap(NnsV2FndExpHeap *exp_heap, void *mem_block)
{
    NnsV2FndMemRegion freed_region;
    NnsV2FndExpMBlock *block_hdr = NNS_V2_EXP_BLOCK_FROM_MEM(mem_block);

    NNSi_FndExpHeapGetRegionOfMBlock(&freed_region, block_hdr);
    NNSi_FndExpHeapRemoveMBlock(&exp_heap->used_list, block_hdr);
    return NNSi_FndExpHeapRecycleRegion(&exp_heap->free_list, &freed_region);
}
