// FUN_020428a0 - readable. matched: src/arm9/FUN_020428a0.c
/* Return the event slot corresponding to enemy_idx relative to the active pool base. */
#include <psz_model3d.h>

void *StageEventMgr_GetSlotByIndex(StageEventMgr *mgr, s32 enemy_idx)
{
    s32 base_idx = EnemyPoolMgr_GetBaseIndex(g_EnemyPoolMgr, 0);

    if (base_idx != STAGE_EVENT_INDEX_NONE) {
        s32 slot_offset = STAGE_EVENT_DELTA(enemy_idx, base_idx);

        if (slot_offset >= 0 && slot_offset < STAGE_EVENT_SLOT_COUNT)
            return mgr->slots[slot_offset];
    }
    return 0;
}
