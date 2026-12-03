// FUN_02098320 - readable. matched: src/arm9/FUN_02098320.c
/* Query up to three nearby targets for an NPC category and compute ranks adjusted for distance and ally claims. */
#include <psz_ui_v7.h>

s32 NpcAi_RankNearbyTargets(NpcTargetMgr *mgr, NpcTargetRankEntry *out_entries, s32 category, void *origin_pos, s32 max_dist)
{
    s32 cand_ids[NPC_TARGET_MAX_COUNT];
    s32 cand_dists[NPC_TARGET_MAX_COUNT];
    s32 slot_i;

    for (slot_i = 0; slot_i < NPC_TARGET_MAX_COUNT; slot_i++) {
        cand_ids[slot_i] = NPC_ACTION_NONE;
        cand_dists[slot_i] = NPC_TARGET_INIT_DIST;
    }
    {
        s32 found_cnt = SpatialTarget_QueryNearest(NpcTargetMgr_GetFilterMask(mgr, category), origin_pos, max_dist,
                                                   cand_ids, cand_dists, NPC_TARGET_MAX_COUNT);
        s32 out_cnt = 0;
        u16 idx;

        for (idx = 0; idx < found_cnt; idx++) {
            s32 prev_j;
            s32 party_k;

            out_entries[idx].category = category;
            out_entries[idx].target_id = cand_ids[idx];
            out_entries[idx].distance = cand_dists[idx];
            out_entries[idx].rank = idx;
            for (prev_j = idx - 1; prev_j >= 0; prev_j--) {
                if (out_entries[prev_j].distance >= NPC_TARGET_FAR_MIN_DIST &&
                    out_entries[idx].distance >= out_entries[prev_j].distance * 4)
                    out_entries[idx].rank++;
            }
            for (party_k = 0; party_k < NPC_AI_SLOT_MAX; party_k++) {
                if (mgr->assigned[party_k].target_id == out_entries[idx].target_id) {
                    if (party_k == category) {
                        if (out_entries[idx].rank)
                            out_entries[idx].rank--;
                    } else
                        out_entries[idx].rank += NPC_TARGET_OTHER_PENALTY;
                }
            }
            out_cnt++;
        }
        return out_cnt;
    }
}
