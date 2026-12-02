// FUN_02050cac - readable. matched: src/arm9/FUN_02050cac.c
/* Destroy and free every linked block in the global combat block pool and clear the head. */
#include <psz_gameplay_v2.h>

void CombatBlockPool_ClearAll(void)
{
    CombatPoolBlock *cur_block = g_CombatBlockPoolHead;
    while (cur_block) {
        CombatPoolBlock *dead_block = cur_block;
        cur_block = cur_block->next;
        if (dead_block) {
            Gp2_CombatBlockDtor(dead_block);
            psz_delete(dead_block);
        }
    }
    g_CombatBlockPoolHead = 0;
}
