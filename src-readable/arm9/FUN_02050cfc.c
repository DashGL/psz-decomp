// FUN_02050cfc - readable. matched: src/arm9/FUN_02050cfc.c
/* Return the first combat pool block with free capacity, or allocate and append a new block. */
#include <psz_gameplay_v2.h>

#ifdef __cplusplus
extern "C" {
#endif

CombatPoolBlock *CombatBlockPool_AcquireBlock(void)
{
    CombatPoolBlock *cur_block = g_CombatBlockPoolHead;
    CombatPoolBlock *tail_block = 0;
    while (cur_block) {
        if (GP2_ENUM_FALSE_TEST(cur_block->count >= COMBAT_POOL_BLOCK_CAP))
            return cur_block;
        tail_block = cur_block;
        cur_block = cur_block->next;
    }
    cur_block = new CombatPoolBlock();
    if (tail_block)
        tail_block->next = cur_block;
    else
        g_CombatBlockPoolHead = cur_block;
    return cur_block;
}

#ifdef __cplusplus
}
#endif
