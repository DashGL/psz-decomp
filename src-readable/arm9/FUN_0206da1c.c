// FUN_0206da1c - readable. matched: src/arm9/FUN_0206da1c.c
/* Filter a weighted resource table by mode, roll a random entry, and look up its resource. */
#include <psz_game_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

void *WeightedTable_DrawResource(void *unused_ctx, G6WeightedTable *table, u32 bank_id, u32 filter_mode)
{
    G6WeightedEntry **picked = G6_AS_WEIGHTED_PTRS(psz_new_array(G6_AS_U32(table->count) * 4u));
    s32 picked_count = 0;
    u32 total_weight = 0;

    for (s32 entry_idx = 0; entry_idx < table->count; entry_idx++) {
        G6WeightedEntry *cand = &table->entries[entry_idx];
        bool eligible = (cand->mode == 0 || (cand->mode == 1 && !filter_mode) ||
                         (cand->mode == 2 && filter_mode));
        if (eligible) {
            picked[picked_count++] = cand;
            total_weight += cand->weight;
        }
    }
    void *found_res = 0;
    u32 roll = GlobalRng_NextRange(GlobalRng_GetInstance(), total_weight);
    s32 pick_idx;
    u32 accum_weight = 0;
    for (pick_idx = 0; pick_idx < picked_count; pick_idx++) {
        G6WeightedEntry *cand = picked[pick_idx];
        accum_weight += cand->weight;
        if (roll < accum_weight) {
            found_res = StageRes_LookupById(g_StageResourceMgr, cand->id, bank_id);
            break;
        }
    }
    if (picked)
        psz_delete_buf(picked);
    return found_res;
}

#ifdef __cplusplus
}
#endif
