// FUN_0203454c - readable. matched: src/arm9/FUN_0203454c.c
/* Recompute an orthogonal camera up-vector from the look-at direction and world Y axis. */
#include <psz_stage_v4.h>

void StageCamera_RecomputeUpBasis(StageCameraV4 *cam)
{
    VecFx32 target_pos;
    VecFx32 eye_pos;
    VecFx32 up_axis;
    vec3_copy(&target_pos, &cam->look_at);
    vec3_copy(&eye_pos, &cam->eye_pos);
    up_axis.x = 0;
    up_axis.y = FX32_ONE;
    up_axis.z = 0;
    {
        VecFx32 forward;
        VecFx32 unit_fwd;
        forward.x = target_pos.x - eye_pos.x;
        forward.y = target_pos.y - eye_pos.y;
        forward.z = target_pos.z - eye_pos.z;
        unit_fwd = forward;
        if (unit_fwd.x || unit_fwd.y || unit_fwd.z)
            VEC_Normalize(&unit_fwd, &unit_fwd);
        {
            VecFx32 right_vec;
            VecFx32 ortho_up;
            VEC_CrossProduct(&forward, &up_axis, &right_vec);
            up_axis = right_vec;
            VEC_CrossProduct(&up_axis, &forward, &ortho_up);
            up_axis = ortho_up;
        }
    }
    cam->up_vec.x = up_axis.x;
    cam->up_vec.y = up_axis.y;
    cam->up_vec.z = up_axis.z;
}
