// FUN_0207f194 - readable. matched: src/arm9/FUN_0207f194.c
/* Initialize an EnemySpawnMgr and allocate a 512-bit-per-group BitSet if non-empty. */
#include <psz_status.h>

EnemySpawnMgr *EnemySpawnMgr_Ctor(EnemySpawnMgr *mgr, int group_count, u32 check_zone)
{
    mgr->bitset = 0;
    mgr->group_count = group_count;
    mgr->active_zone = SPAWN_MGR_ZONE_NONE;
    mgr->check_zone = check_zone;
    if (group_count > 0) {
        u32 total_bits = mgr->group_count << SPAWN_MGR_GROUP_SHIFT;
        BitSet *alloc_set = psz_new(sizeof(BitSet));

        if (alloc_set)
            alloc_set = BitSet_Ctor(alloc_set, total_bits);
        mgr->bitset = alloc_set;
    }
    return mgr;
}
