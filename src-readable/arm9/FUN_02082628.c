// FUN_02082628 - readable. matched: src/arm9/FUN_02082628.c
/* Pick a random room template variant whose pair differs from all adjacent rooms of the same category. */
#include <psz_gameplay_v5.h>

u32 RoomGen_PickNonRepeatingVariant(void *unused_ctx, RoomMapEntry *entries, s32 room_count,
                                    RoomVariantCandidates *candidates, RoomGenNode *node, s32 category)
{
    RoomMapEntry *adj_entries[ROOMGEN_MAX_NEIGHBORS];
    u8 valid_indices[ROOMGEN_MAX_NEIGHBORS];
    u8 valid_count, cand_idx;
    s8 *adj_ids;
    s32 dir_idx;
    u32 cand_total = candidates->count;

    if (cand_total == 1)
        return 0;
    adj_ids = node->neighbors;
    for (dir_idx = 0; dir_idx < ROOMGEN_MAX_NEIGHBORS; dir_idx++) {
        s32 nbr_id = adj_ids[dir_idx];

        if (nbr_id >= 0 && nbr_id < room_count)
            adj_entries[dir_idx] = &entries[nbr_id];
        else
            adj_entries[dir_idx] = 0;
    }
    valid_count = 0;
    for (cand_idx = 0; cand_idx < cand_total; cand_idx++) {
        s32 is_unique = 1;
        s8 *pair_vals = candidates->pairs + 2 * cand_idx;

        for (dir_idx = 0; dir_idx < ROOMGEN_MAX_NEIGHBORS; dir_idx++) {
            RoomMapEntry *nbr = adj_entries[dir_idx];

            if (nbr && category == nbr->category &&
                pair_vals[0] == nbr->variant_a && pair_vals[1] == nbr->variant_b) {
                is_unique = 0;
                break;
            }
        }
        if (is_unique && valid_count < ROOMGEN_MAX_NEIGHBORS) {
            valid_indices[valid_count] = cand_idx;
            valid_count++;
        }
    }
    if (valid_count == 0)
        return RoomGen_RandRange(cand_total);
    return valid_indices[RoomGen_RandRange(valid_count)];
}
