// FUN_0209806c - readable. matched: src/arm9/FUN_0209806c.c
/* Collect candidate records for a valid category (0..4) and return the ID with the lowest score. */
#include <psz_net_ext.h>

s32 NpcAiMgr_FindBestSlotId(void *ai_mgr, s32 category, s32 arg_val, s32 extra_val)
{
    NpcCandidateScore candidates[3];
    s32 best_id;
    s32 cand_count;

    if (category < 0 || category >= NPC_SLOT_COUNT)
        return -1;
    best_id = -1;
    cand_count = NpcAiMgr_CollectCandidates(ai_mgr, candidates, category, arg_val, extra_val);
    {
        u32 best_score = NPC_BEST_SCORE_INIT;
        s32 cand_idx;

        for (cand_idx = 0; cand_idx < cand_count; cand_idx++) {
            if (candidates[cand_idx].score < best_score) {
                best_id = candidates[cand_idx].id;
                best_score = candidates[cand_idx].score;
            }
        }
    }
    return best_id;
}
