// FUN_020c3a9c - readable. matched: src/arm9/FUN_020c3a9c.c
/* Initialize all 3 bank heads and 24 node entries of a VramNodePool and return it. */
#include <psz_engine_ext.h>

VramNodePoolExt *VramNodePool_Init(VramNodePoolExt *pool)
{
    s32 bank_idx;
    s32 slot_idx;

    VramNodePool_InitHeads(pool);
    VramNodePool_InitNodes(&pool->nodes[0][0], EXT_VRAM_POOL_END(pool));
    for (bank_idx = 0; bank_idx < VRAM_EXT_BANK_COUNT; bank_idx++) {
        pool->bank_heads[bank_idx] = 0;
        for (slot_idx = 0; slot_idx < VRAM_EXT_SLOTS_PER_BANK; slot_idx++)
            VramNode_Reset(&pool->nodes[bank_idx][slot_idx]);
    }
    return pool;
}
