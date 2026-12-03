// FUN_0206e2a4 - readable. matched: src/arm9/FUN_0206e2a4.c
/* Scan all 8 boss slots and remove, clear HUD, detach, and delete any boss flagged as defeated or removable. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void StageBossMgr_PruneDefeated(G8StageBossPruneMgr *mgr)
{
    for (int slot_idx = 0; slot_idx < G8_STAGE_BOSS_SLOTS; slot_idx++) {
        G8StageBossDeletable **boss_slots = mgr->pool->slots;
        if (boss_slots[slot_idx]) {
            G8StageBossInfo *boss_info = G8StageBoss_FindInfo(mgr, boss_slots[slot_idx]->spawn_id);
            if (boss_info) {
                G8StageBossDeletable *boss = boss_slots[slot_idx];
                bool defeated = false;
                if (G8_CPP_BOOL_NZ(boss->status_flags & G8_BOSS_FLAG_DEAD)) {
                    if (G8_CPP_BOOL_NZ(boss_info->state_flags & 1))
                        defeated = true;
                }
                if (G8_CPP_BOOL_NZ(boss->remove_flags & G8_BOSS_FLAG_REMOVE) || defeated) {
                    G8StageBoss_MarkCleared(mgr->cleared_tbl, boss->spawn_id);
                    G8BossHudOv4_ClearSlot(G8BossHudOv4_GetInstance(), slot_idx);
                    G8BossObj_Detach(boss_slots[slot_idx]);
                    delete boss_slots[slot_idx];
                    boss_slots[slot_idx] = 0;
                }
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
