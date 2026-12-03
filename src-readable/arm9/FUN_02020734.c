// FUN_02020734 - readable. matched: src/arm9/FUN_02020734.c
/* Link a contiguous array of VRAM free-block nodes into a doubly-linked node pool. */
#include <psz_nns_arm_v2.h>

NnsGfdLnkVramBlock *NNSi_GfdInitLnkVramBlockPool(NnsGfdLnkVramBlock *pool, u32 block_count)
{
    u32 idx;

    for (idx = 0; idx < block_count - 1; idx++) {
        pool[idx].next = &pool[idx + 1];
        pool[idx + 1].prev = &pool[idx];
    }
    pool[0].prev = 0;
    NNS2_LAST_BLOCK_NEXT_PTR(pool, block_count) = 0;
    return pool;
}
