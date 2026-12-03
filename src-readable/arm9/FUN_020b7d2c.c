// FUN_020b7d2c - readable. matched: src/arm9/FUN_020b7d2c.c
/* Collect up to max_count nearest valid field target IDs (and optional distances) sorted ascending from origin. */
#include "psz_game_v10.h"

#ifdef __cplusplus
extern "C" {
#endif

int FieldObj_FindNearestTargets(int exclude_id, const void *origin, const int *max_dist, int *out_ids, int *out_dists, int max_count)
{
    int target_pos[3], delta_vec[3];
    int aux_out, dist, cur_id;
    int found_count = 0;
    int total_objs, idx;
    int *best_dists;

    if (out_ids && max_count > 0) {
        void *target_mgr = G10_TargetListMgr;
        cur_id = G10_TargetListGetFirst(target_mgr, found_count);
        total_objs = G10_TargetListGetCount(target_mgr);
        if (cur_id == -1)
            return 0;
        best_dists = G10_AS_INT_PTR(G10_HeapAllocArray(max_count, 4, 0, 0, 0));
        for (int slot = 0; slot < max_count; slot++) {
            best_dists[slot] = *max_dist;
            out_ids[slot] = -1;
        }
        for (idx = 0; idx < total_objs; idx++, cur_id++) {
            G10FieldTargetObj *target;
            if (cur_id == exclude_id)
                continue;
            target = G10_AS_FIELD_TARGET(G10_ObjectSlotDeref(G10_ObjectPoolGetSlot(G10_ObjectPoolMgr, cur_id)));
            if (!target || !target->info || G10_ENUM_BOOL(target->info->flags & G10_TARGET_FLAG_INACTIVE))
                continue;
            if (!target->get_target_pos(target_pos, &aux_out, exclude_id))
                continue;
            G10_Vec3Sub(delta_vec, target_pos, origin);
            G10_Vec3Length(&dist, delta_vec);
            for (int slot = 0; slot < max_count; slot++) {
                if (G10_ENUM_BOOL(dist < best_dists[slot])) {
                    for (int shift = max_count - 1; shift > slot; shift--) {
                        out_ids[shift] = out_ids[shift - 1];
                        best_dists[shift] = best_dists[shift - 1];
                    }
                    out_ids[slot] = cur_id;
                    best_dists[slot] = dist;
                    break;
                }
            }
        }
        for (int slot = 0; slot < max_count; slot++) {
            if (out_ids[slot] != -1) {
                found_count++;
                if (out_dists)
                    out_dists[slot] = best_dists[slot];
            }
        }
        if (best_dists)
            G10_HeapFreeBlock(best_dists);
    }
    return found_count;
}

#ifdef __cplusplus
}
#endif
