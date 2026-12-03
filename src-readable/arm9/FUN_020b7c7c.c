// FUN_020b7c7c - readable. matched: src/arm9/FUN_020b7c7c.c
/* Scan active field target objects and return the ID of the nearest valid target within max_dist, or -1. */
#include "psz_game_v10.h"

#ifdef __cplusplus
extern "C" {
#endif

int FieldObj_FindNearestTarget(int exclude_id, const void *origin, const int *max_dist)
{
    int target_pos[3];
    int delta_vec[3];
    void *target_mgr = G10_TargetListMgr;
    int cur_id = G10_TargetListGetFirst(target_mgr, 0);
    int total = G10_TargetListGetCount(target_mgr);
    int aux_out;
    int dist_val;

    if (cur_id == -1)
        return -1;
    int best_id = -1;
    int best_dist = *max_dist;
    for (int idx = 0; idx < total; idx++, cur_id++) {
        G10FieldTargetObj *target;
        if (cur_id == exclude_id)
            continue;
        target = G10_AS_FIELD_TARGET(G10_ObjectSlotDeref(G10_ObjectPoolGetSlot(G10_ObjectPoolMgr, cur_id)));
        if (!target || !target->info || G10_ENUM_BOOL(target->info->flags & G10_TARGET_FLAG_INACTIVE))
            continue;
        if (!target->get_target_pos(target_pos, &aux_out, exclude_id))
            continue;
        G10_Vec3Sub(delta_vec, target_pos, origin);
        G10_Vec3Length(&G10_VOL_LOAD_S32(dist_val), delta_vec);
        if (G10_ENUM_BOOL(best_dist > G10_VOL_LOAD_S32(dist_val))) {
            best_dist = G10_VOL_LOAD_S32(dist_val);
            best_id = cur_id;
        }
    }
    return best_id;
}

#ifdef __cplusplus
}
#endif
