// FUN_02037294 - readable. matched: src/arm9/FUN_02037294.c
/* Select the nearest targetable party member, also considering nearby enemies when the actor is confused (status 3). */
#include "psz_game_v9.h"

s32 EnemyAI_FindNearestTarget(G9TargetEnemyObj *self, VecFx32 *origin)
{
    s32 best_slot = -1, slot_idx, best_dist;
    VecFx32 member_pos, other_pos, diff_vec, delta_vec;
    s32 cur_dist;
    for (slot_idx = 0; slot_idx <= G9_PARTY_MAX_IDX; slot_idx++) {
        G9TargetPlayerObj *member = G9_AS_TARGET_PLAYER(
            G9PlayerHandle_Deref(G9EnemyMgr_LookupHandle(g_G9EnemyLookupMgr, G9_AS_U32(slot_idx))));
        if (member && G9Player_IsTargetable(member)) {
            vec3_copy(&member_pos, &member->pos);
            G9Vec3_Sub(&diff_vec, &member_pos, origin);
            G9Vec3_LengthSq(&cur_dist, &diff_vec);
            if (best_slot == -1 || G9_ENUM_BOOL(best_dist > cur_dist)) {
                best_dist = cur_dist;
                best_slot = slot_idx;
            }
        }
    }
    if (self->resist_ctx && G9EnemyResist_GetBase(self->resist_ctx) == G9_STATUS_CONFUSED) {
        slot_idx = G9Enemy_FindNearestOther(self->actor_id, origin);
        if (slot_idx >= 0 && slot_idx != G9_AS_S32(self->actor_id)) {
            G9TargetEnemyObj *other = G9_AS_TARGET_ENEMY(
                G9EnemyHandle_Deref(G9EnemyMgr_LookupHandle(g_G9EnemyLookupMgr, G9_AS_U32(slot_idx))));
            if (other && other->ai_flags && !G9_ENUM_BOOL(other->ai_flags->state_flags & G9_ENEMY_AI_FLAG_UNTARGET)) {
                s32 other_dist;
                other_pos = other->pos;
                G9Vec3_Sub(&delta_vec, &other_pos, origin);
                G9Vec3_LengthSq(&other_dist, &delta_vec);
                if (best_slot == -1 || G9_ENUM_BOOL(best_dist > other_dist))
                    best_slot = slot_idx;
            }
        }
    }
    return best_slot;
}
