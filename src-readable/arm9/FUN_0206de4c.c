// FUN_0206de4c - readable. matched: src/arm9/FUN_0206de4c.c
/* Clear all 8 stage boss HUD slots and objects, release the boss pool, stop channel 4, and clean up stage overlays. */
#include "psz_game_v8.h"

#pragma opt_strength_reduction off

void StageBossMgr_Teardown(G8StageBossMgr *mgr)
{
    int slot_idx;
    for (slot_idx = 0; slot_idx < G8_STAGE_BOSS_SLOTS; slot_idx++) {
        G8StageBossObj **boss_slots;
        G8BossHud_ClearSlot(G8BossHud_GetInstance(), slot_idx);
        boss_slots = mgr->pool->slots;
        if (boss_slots[slot_idx]) {
            G8BossObj_Detach(boss_slots[slot_idx]);
            if (boss_slots[slot_idx])
                boss_slots[slot_idx]->vtbl->destroy(boss_slots[slot_idx]);
            boss_slots[slot_idx] = 0;
        }
    }
    if (mgr->pool->reset_stage_flag) {
        G8StageSessionInfo *session = g_G8StageSessionInfo;
        G8StageFlow_NotifyArea(G8StageFlow_GetInstance(), session->area_id, session->sub_area_id, 0, 1);
    }
    if (mgr->pool) {
        psz_delete(mgr->pool);
        mgr->pool = 0;
    }
    mgr->active_id = -1;
    G8Sound_StopChannel(G8_STAGE_TEARDOWN_CHANNEL);
    G8StageOverlay_ReleaseA(g_G8StageOverlayCtx);
    G8StageOverlay_ReleaseB(g_G8StageOverlayCtx);
}
