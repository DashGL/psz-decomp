// FUN_02020930 - readable. matched: src/arm9/FUN_02020930.c
/* Coalesce all contiguous free VRAM blocks across a linked free list. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdMergeAllFreeBlocks(NnsGfdLnkVramBlock **free_list, NnsGfdLnkVramBlock **node_pool)
{
    NnsGfdLnkVramBlock *cur = *free_list;
    u32 span[2];

    while (cur) {
        span[0] = cur->addr;
        span[1] = cur->addr + cur->size;
        if (NNSi_GfdMergeFreeBlockRange(free_list, node_pool, span)) {
            cur->addr = span[0];
            cur->size = span[1] - span[0];
            cur = *free_list;
        } else
            cur = cur->next;
    }
}
