// FUN_02097de8 - readable. matched: src/arm9/FUN_02097de8.c
/* Record player trail waypoints into a 4-entry ring buffer, tick all 5 party AI slots, and tick the preset scheduler. */
#include "psz_game_v10.h"

void PartyAiMgr_Update(G10PartyAiMgr *mgr)
{
    VecFx32 cur_pos, diff;
    int idx, dist_sq;

    ++mgr->trail_tick;
    if (mgr->trail_tick >= 30) {
        mgr->trail_tick = 0;
        ++mgr->trail_epoch;
    }
    if (!mgr->trail_tick && G10_ActorGetWorldPos(G10_LocalPlayerGetId(), &cur_pos)) {
        if (mgr->trail_head >= 0 && mgr->trail_head < mgr->trail_count) {
            VecFx32 *diff_ptr;
            G10_Vec3Sub(&diff, &mgr->trail_pts[mgr->trail_head], &cur_pos);
            diff_ptr = G10_VEC_PTR_VOL(diff);
            dist_sq = G10_FX_MUL_ROUND(diff_ptr->x, diff_ptr->x) +
                      G10_FX_MUL_ROUND(diff_ptr->y, diff_ptr->y) +
                      G10_FX_MUL_ROUND(diff_ptr->z, diff_ptr->z);
            if (dist_sq >= G10_PARTY_TRAIL_DIST_SQ) {
                ++mgr->trail_head;
                if (mgr->trail_head >= G10_PARTY_TRAIL_CAP)
                    mgr->trail_head -= G10_PARTY_TRAIL_CAP;
                mgr->trail_pts[mgr->trail_head] = cur_pos;
                ++mgr->trail_count;
                if (mgr->trail_count > G10_PARTY_TRAIL_CAP)
                    mgr->trail_count = G10_PARTY_TRAIL_CAP;
            }
        } else {
            mgr->trail_head = 0;
            mgr->trail_pts[0] = cur_pos;
            ++mgr->trail_count;
        }
    }
    if (mgr->cmd_timer > 0) {
        --mgr->cmd_timer;
        if (mgr->cmd_timer <= 0)
            G10_PartyAiApplyCommand(mgr, mgr->pending_cmd);
    }
    --mgr->refresh_timer;
    if (mgr->refresh_timer <= 0)
        G10_PartyTargetCacheBegin(mgr->target_cache);
    for (idx = 0; idx < G10_PARTY_AI_SLOTS; idx++) {
        if (mgr->slot_ai[idx] && mgr->slot_active[idx]) {
            if (mgr->refresh_timer <= 0)
                G10_PartySlotRefresh(mgr->slot_ai[idx]);
            G10_PartySlotTick(mgr->slot_ai[idx]);
        }
    }
    if (mgr->refresh_timer <= 0) {
        G10_PartyTargetCacheEnd(mgr->target_cache);
        mgr->refresh_timer = G10_PARTY_AI_REFRESH_PERIOD;
    }
    if (mgr->preset_sched)
        PresetScheduler_Tick(mgr->preset_sched);
}
