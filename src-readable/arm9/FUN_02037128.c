// FUN_02037128 - readable. matched: src/arm9/FUN_02037128.c
/* Rotate a unit XZ heading vector toward a target direction clamped by a maximum angular step. */
#include <psz_stage_v5.h>

s32 StageActor_ClampTurnDirV5(void *actor_ctx, VecFx32 *out_dir, VecFx32 *from_dir, VecFx32 *to_dir, u16 max_step)
{
    VecFx32 stepped_dir;
    VecFx32 norm_to;
    VecFx32 norm_from;
    s32 side_dot = 0;
    s32 align_dot;
    s32 bound_dot;
    u32 base_yaw;

    stepped_dir.x = 0;
    stepped_dir.y = 0;
    stepped_dir.z = FX32_ONE;
    norm_to = *to_dir;
    VecFx32_NormalizeXZV5(&norm_to);
    norm_from = *from_dir;
    VecFx32_NormalizeXZV5(&norm_from);
    {
        VecFx32 perp_from = norm_from;
        VecFx32_RotateYawV5(&perp_from, STAGE_STEER_QUARTER_CIRCLE);
        side_dot = Arm_VecDotV5(&perp_from, &norm_to);
    }
    base_yaw = Arm_Atan2YawV5(norm_from.x, norm_from.z);
    VecFx32_RotateYawV5(&stepped_dir, STAGE_V5_U16(base_yaw + ((side_dot > 0) ? max_step : STAGE_STEER_FULL_CIRCLE - max_step)));
    align_dot = Arm_VecDotV5(&norm_from, &norm_to);
    bound_dot = Arm_VecDotV5(&norm_from, &stepped_dir);
    if (bound_dot > 0 && STAGE_V5_GE_BOOL(align_dot, bound_dot))
        stepped_dir = norm_to;
    {
        s32 dot_diff = STAGE_V5_SUB_S32(align_dot, bound_dot);
        if (dot_diff <= STAGE_STEER_DOT_EPSILON && dot_diff >= -STAGE_STEER_DOT_EPSILON)
            stepped_dir = norm_to;
    }
    *out_dir = stepped_dir;
    return 1;
}
