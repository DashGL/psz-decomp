// FUN_020446f8 - readable. matched: src/arm9/FUN_020446f8.c
/* Accumulate XZ collision pushback across all active collider slots into out_push. */
#include <psz_model3d.h>

s32 ColliderList_AccumPushback(ModelPartOwner *owner, VecFx32 *out_push)
{
    s32 col_idx;
    s32 hit_any;

    *out_push = g_ZeroVec3;
    hit_any = 0;
    for (col_idx = 0; col_idx < owner->collider_count; col_idx++) {
        void *col_mgr = ColliderMgr_GetInstance();
        u32 push_xz[2];

        if (ColliderMgr_GetPushbackXZ(col_mgr, owner->colliders[col_idx].handle, push_xz)) {
            u32 push_x = push_xz[0];
            u32 push_z = push_xz[1];

            out_push->x += push_x;
            out_push->z += push_z;
            hit_any = 1;
        }
    }
    return hit_any;
}
