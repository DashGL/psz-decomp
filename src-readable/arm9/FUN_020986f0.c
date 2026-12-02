// FUN_020986f0 - readable. matched: src/arm9/FUN_020986f0.c
/* Project a ray step count along a direction from origin and return the displacement from the actor's position. */
#include <psz_ui_v5.h>

s32 NpcFollowCtrl_ProjectRayStep(NpcFollowCtrl *ctrl, VecFx32 *out_delta, s32 *out_steps, VecFx32 *origin_pos, VecFx32 *ray_dir)
{
    FieldActorSpatial *spatial = FieldActor_FindSpatial(ctrl->actor_id);
    s32 step_count, scaled_fx;
    VecFx32 scaled_vec, disp_vec, end_pos, actor_pos;

    if (spatial) {
        step_count = NpcFollowCtrl_CalcRaySteps(ctrl, origin_pos, ray_dir);
        if (step_count > 0) {
            scaled_fx = step_count << NPC_FOLLOW_FX32_SHIFT;
            VecFx32_ScaleFromPtr(&scaled_vec, &scaled_fx, ray_dir);
            vec3_copy(&actor_pos, &spatial->pos);
            VecFx32_Add(&end_pos, origin_pos, &scaled_vec);
            VecFx32_Sub(&disp_vec, &end_pos, &actor_pos);
            *out_delta = disp_vec;
            *out_steps = step_count;
            return 1;
        }
    }
    return 0;
}
