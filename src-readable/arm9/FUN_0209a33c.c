// FUN_0209a33c - readable. matched: src/arm9/FUN_0209a33c.c
/* Build a collision shape from the stage hit collider's bounds, attach it, and activate its collision mode. */
#include <psz_ui_v5.h>

void StageHitProxy_ActivateCollider(StageHitCollider *collider, s32 opt_param)
{
    u8 bounds_buf[0x28];
    u8 shape_buf[0x0c];

    CollisionShape_Init(shape_buf);
    if (StageHitCollider_BuildShape(bounds_buf, &collider->pos_a, &collider->pos_b, collider->radius_or_yaw)) {
        StageHitDesc12 desc;
        StageHitOpt8 opt;

        CollisionShape_SetMask(shape_buf, STAGE_HIT_COLLIDER_PARAM_16);
        Ui_MemZero(&desc, STAGE_HIT_COLLIDER_DESC_BYTES);
        desc.kind_id = STAGE_HIT_COLLIDER_TYPE_3;
        Ui_MemZero(&opt, STAGE_HIT_COLLIDER_OPT_BYTES);
        opt.param_val = opt_param;
        if (StageHitCollider_Attach(collider, shape_buf, &desc, &opt))
            CollisionSys_SetHandleMode(CollisionSys_GetInstance(), collider->hit_handle, STAGE_HIT_COLLIDER_NOTIFY_2);
    }
}
