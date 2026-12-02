// FUN_020447d4 - readable. matched: src/arm9/FUN_020447d4.c
/* Query the world XZ center of collider slot col_idx into out_center (with y = 0). */
#include <psz_model3d.h>

s32 ColliderList_GetSlotCenter(ModelPartOwner *owner, s32 col_idx, VecFx32 *out_center)
{
    if (col_idx >= 0 && col_idx < owner->collider_count) {
        void *col_mgr = ColliderMgr_GetInstance();
        ColliderRecord *rec = ColliderMgr_GetRecord(col_mgr, owner->colliders[col_idx].handle, 0);

        if (rec) {
            s32 center_xz[2];

            ColliderShape_ExtractCenterXZ(rec->body, center_xz);
            out_center->x = center_xz[0];
            out_center->y = 0;
            out_center->z = center_xz[1];
            return 1;
        }
    }
    return 0;
}
