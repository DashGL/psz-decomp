// FUN_02044a98 - readable. matched: src/arm9/FUN_02044a98.c
/* Enable or disable a collider box in the collision manager and update its collision layer flags. */
#include <psz_stage_v5.h>

void ColliderBox_SetFlagsV5(ColBoxObjV5 *box, u32 state_flags)
{
    ColShapeRecV5 shape_copy;
    u32 col_handle = box->handle;
    u32 is_locked = 1;

    if (!(box->lock_flags & 1))
        is_locked = 0;
    if (!is_locked && (state_flags & COL_FLAG_ENABLE) == COL_FLAG_ENABLE) {
        ColShapeRecV5 *cur_shape = ColMgr_GetShapeRecV5(BoneMgr_GetInstanceV5(), col_handle, 0);
        if (cur_shape) {
            shape_copy = *cur_shape;
            shape_copy.words[1] &= ~3u;
            if ((state_flags & COL_FLAG_MASK_A) == COL_FLAG_MASK_A)
                shape_copy.words[1] |= 1;
            if ((state_flags & COL_FLAG_MASK_B) == COL_FLAG_MASK_B)
                shape_copy.words[1] |= 2;
            ColMgr_SetShapeRecV5(BoneMgr_GetInstanceV5(), col_handle, 0, &shape_copy);
        }
        ColMgr_EnableHandleV5(BoneMgr_GetInstanceV5(), col_handle);
    } else
        ColMgr_DisableHandleV5(BoneMgr_GetInstanceV5(), col_handle);

    if ((state_flags & COL_FLAG_SENSOR) == COL_FLAG_SENSOR)
        box->sensor_flags |= 1;
    else
        box->sensor_flags &= ~1;
}
