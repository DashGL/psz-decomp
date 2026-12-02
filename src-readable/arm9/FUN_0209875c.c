// FUN_0209875c - readable. matched: src/arm9/FUN_0209875c.c
/* Compute the reversed ray-scaled displacement from the NPC actor to an origin point and write it out. */
#include <psz_ui_v5.h>

s32 NpcFollowCtrl_CheckReverseOffset(NpcFollowCtrl *ctrl, VecFx32 *out_delta, s32 *out_steps, VecFx32 *origin_pos, VecFx32 *ray_dir)
{
    FieldActorSpatial *spatial = FieldActor_FindSpatial(ctrl->actor_id);
    VecFx32 to_origin, actor_pos, diff_vec, neg_vec, scaled_vec;
    s32 scaled_fx;

    if (spatial) {
        vec3_copy(&actor_pos, &spatial->pos);
        VecFx32_Sub(&to_origin, origin_pos, &actor_pos);
        *out_steps = NpcFollowCtrl_CalcRaySteps(ctrl, origin_pos, ray_dir);
        scaled_fx = *out_steps << NPC_FOLLOW_FX32_SHIFT;
        vec3_set(&neg_vec, -to_origin.x, -to_origin.y, -to_origin.z);
        VecFx32_ScaleFromPtr(&scaled_vec, &scaled_fx, ray_dir);
        VecFx32_Sub(&diff_vec, &neg_vec, &scaled_vec);
        *out_delta = diff_vec;
        return 1;
    }
    return 0;
}
