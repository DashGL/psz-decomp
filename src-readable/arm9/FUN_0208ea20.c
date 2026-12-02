// FUN_0208ea20 - readable. matched: src/arm9/FUN_0208ea20.c
/* Register a StageDoor collider for mode 0 or emit open effect and release collider for mode 1. */
#include <psz_net.h>

void StageDoor_SetCollision(StageDoor *door, s32 action_mode)
{
    s32 shape_buf[9];
    VecFx32 reg_pos;
    VecFx32 fx_pos;

    if (action_mode == 0) {
        StageDoorColliderSrc *col_src = StageObjBase_GetColliderSrc(door);

        if (col_src) {
            StageObjBase_GetPos(&reg_pos, door);
            if (ColliderShape_BuildTemp(shape_buf, col_src->shape_data, &reg_pos, door->yaw_extra)) {
                void *collider_mgr = ColliderMgr_GetInstance();

                if (collider_mgr)
                    door->collider_handle = ColliderMgr_Register(collider_mgr, shape_buf);
            }
        }
    } else if (action_mode == 1) {
        void *collider_mgr;

        if (!StageFx_IsSuppressed()) {
            StageObjBase_GetPos(&fx_pos, door);
            StageFx_EmitPos(0, 8, &fx_pos);
        }
        collider_mgr = ColliderMgr_GetInstance();
        if (collider_mgr) {
            ColliderMgr_Unregister(collider_mgr, door->collider_handle);
            door->collider_handle = NET_SENTINEL_NONE;
        }
    }
}
