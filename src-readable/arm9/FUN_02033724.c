// FUN_02033724 - readable. matched: src/arm9/FUN_02033724.c
/* Map a stage ID to a pair of non-negative indices and look it up in the stage manager. */
#include <psz_stage_v2.h>

void *StageMgr_FindByPairId(u32 stage_id)
{
    StagePair16 idx_pair;
    StageMgr_ResolvePairId(&idx_pair, stage_id);
    if (idx_pair.first >= 0 && idx_pair.second >= 0) {
        void *stage_mgr = g_StageManager;
        if (stage_mgr)
            return StageMgr_LookupByPair(stage_mgr, idx_pair.first, idx_pair.second);
    }
    return 0;
}
