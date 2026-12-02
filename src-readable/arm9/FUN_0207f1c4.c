// FUN_0207f1c4 - readable. matched: src/arm9/FUN_0207f1c4.c
/* Destroy and free the BitSet owned by an EnemySpawnMgr. */
#include <psz_status.h>

EnemySpawnMgr *EnemySpawnMgr_Dtor(EnemySpawnMgr *mgr)
{
    BitSet *owned_set = mgr->bitset;

    if (owned_set) {
        BitSet_DeleteOwned(owned_set);
        mgr->bitset = 0;
    }
    return mgr;
}
