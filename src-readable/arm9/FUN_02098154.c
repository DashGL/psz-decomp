// FUN_02098154 - readable. matched: src/arm9/FUN_02098154.c
/* Measure distance from ref_pos to target slot_idx and return -1 if below min, +1 if above max, or 0 if in range. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

int TargetSlotMgr_ClassifyDist(G8TargetSlotMgr *mgr, int slot_idx, const VecFx32 *ref_pos, s32 *min_dist, s32 *max_dist)
{
    VecFx32 entity_pos;
    VecFx32 point_pos;
    VecFx32 entity_delta;
    s32 measured = g_G8MaxDistance;
    VecFx32 point_delta;
    s32 hit_radius;
    if (slot_idx >= 0 && slot_idx < G8_TARGET_SLOT_COUNT) {
        if (G8TargetId_IsEntity(mgr->slots[slot_idx].target_id)) {
            G8TargetableEntity *ent = G8_AS_TARGETABLE_ENTITY(G8TargetEntity_Find(mgr->slots[slot_idx].target_id));
            if (ent) {
                if (ent->get_hit_sphere(&entity_pos, &hit_radius, G8TargetSlot_GetSubIndex(mgr, slot_idx))) {
                    G8Vec3_Sub(&entity_delta, &entity_pos, ref_pos);
                    measured = VEC_Mag(&entity_delta) - hit_radius;
                }
            }
        } else if (G8TargetId_IsPoint(mgr->slots[slot_idx].target_id)) {
            if (G8TargetSlot_GetPointPos(mgr, slot_idx, &point_pos)) {
                G8Vec3_Sub(&point_delta, &point_pos, ref_pos);
                measured = VEC_Mag(&point_delta);
            }
        }
    }
    if (G8_SELECT_NZ(measured < *min_dist))
        return -1;
    if (G8_SELECT_NZ(measured > *max_dist))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
