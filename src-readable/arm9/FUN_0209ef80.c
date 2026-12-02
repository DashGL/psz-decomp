// FUN_0209ef80 - readable. matched: src/arm9/FUN_0209ef80.c
/* Return nonzero if the resolved world-FX rank table entry has a positive count. */
#include <psz_ui_v3.h>

u32 WorldFxSlotMgr_IsRankPositive(WorldFxSlotMgr *mgr, const WorldFxSlotKey *key)
{
    s32 rank_offset = WorldFxSlotMgr_CalcRankOffset(mgr, key);

    if (rank_offset >= 0 && rank_offset < WORLD_FX_RANK_TABLE_LEN) {
        if (mgr->rank_counts[rank_offset] > 0)
            return 1;
        return 0;
    }
    return 0;
}
