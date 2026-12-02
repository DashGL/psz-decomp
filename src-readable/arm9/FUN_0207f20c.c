// FUN_0207f20c - readable. matched: src/arm9/FUN_0207f20c.c
/* Query whether any of the 4 sub-bits for (group_idx, entry_idx) are set. */
#include <psz_status.h>

int EnemySpawnMgr_Query(EnemySpawnMgr *mgr, int *out_found, int entry_idx, int group_idx)
{
    int bit_val;
    int sub_idx;
    int base_bit;

    if (entry_idx < 0)
        return 0;
    if (!mgr->bitset)
        return 0;
    if (group_idx < 0 || mgr->group_count <= group_idx)
        return 0;
    if (entry_idx >= SPAWN_MGR_ENTRY_LIMIT)
        return 0;
    base_bit = SPAWN_MGR_SUB_COUNT * (entry_idx + SPAWN_MGR_ENTRY_LIMIT * group_idx);
    *out_found = 0;
    bit_val = 0;
    for (sub_idx = 0; sub_idx < SPAWN_MGR_SUB_COUNT; sub_idx++) {
        if (!BitSet_GetBit(mgr->bitset, &bit_val, base_bit + sub_idx))
            return 0;
        if (bit_val) {
            *out_found = 1;
            break;
        }
    }
    return 1;
}
