// FUN_02086a90 - readable. matched: src/arm9/FUN_02086a90.c
/* Choose the best party slot target (0..3) by highest aggro score, falling back to the nearest valid slot. */
#include "psz_game_v8.h"

int EnemyAI_SelectBestTarget(G8TargetEvalOwner *owner)
{
    int top_score = 0;
    int best_slot = -1;
    s32 min_dist = g_G8MaxDistance;
    int near_slot = -1;
    VecFx32 *origin = &owner->pos;
    int slot_idx;
    for (slot_idx = 0; slot_idx <= 3; slot_idx++) {
        G8TargetActorPos *member = G8Party_GetSlotActor(slot_idx);
        if (member) {
            VecFx32 delta, member_pos;
            s32 cur_dist;
            int aggro_val;
            vec3_copy(&member_pos, &member->pos);
            G8Vec3_Sub(&delta, origin, &member_pos);
            G8Vec3_Length(&cur_dist, &delta);
            if (near_slot == -1 || G8_SELECT_NZ(!(min_dist <= cur_dist))) {
                min_dist = cur_dist;
                near_slot = slot_idx;
            }
            aggro_val = G8Aggro_GetSlotScore(G8_AGGRO_TABLE_PTR(owner), slot_idx);
            if (best_slot == -1 || top_score < aggro_val) {
                top_score = aggro_val;
                best_slot = slot_idx;
            }
        }
    }
    if (best_slot != -1)
        return best_slot;
    return (near_slot != -1) ? near_slot : -1;
}
