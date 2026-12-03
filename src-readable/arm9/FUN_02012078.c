// FUN_02012078 - readable. matched: src/arm9/FUN_02012078.c
/* Coalesce a freed exp-heap address range with adjacent free blocks and reinsert if large enough. */
#include "psz_sdk_arm_v4.h"

u32 NNSi_FndRecycleExpHeapRegion(NnsV4FndExpHeapMBlockList *free_list, const NnsV4FndExpHeapRegion *in_region)
{
    NnsV4FndExpHeapRegion merged = *in_region;
    NnsV4FndExpHeapMBlock *cur_blk;
    NnsV4FndExpHeapMBlock *prev_blk = 0;
    u32 new_blk;

    for (cur_blk = free_list->head; cur_blk; cur_blk = cur_blk->next) {
        if (SDK_V4_U32(cur_blk) < in_region->start) {
            prev_blk = cur_blk;
            continue;
        }
        if (SDK_V4_U32(cur_blk) == in_region->end) {
            merged.end = cur_blk->block_size + SDK_V4_U32(cur_blk + 1);
            NNS_V4_FndExpRemoveMBlock(free_list, cur_blk);
        }
        break;
    }
    if (prev_blk) {
        u32 prev_end = prev_blk->block_size + SDK_V4_U32(prev_blk + 1);
        if (prev_end == in_region->start) {
            merged.start = SDK_V4_U32(prev_blk);
            prev_blk = NNS_V4_FndExpRemoveMBlock(free_list, prev_blk);
        }
    }
    if (merged.end - merged.start < NNS_V4_FND_EXP_MIN_BLOCK_SIZE)
        return 0;
    new_blk = NNS_V4_FndExpInitMBlock(&merged, NNS_V4_FND_EXP_FREE_SIG);
    NNS_V4_FndExpInsertMBlock(free_list, new_blk, prev_blk);
    return 1;
}
