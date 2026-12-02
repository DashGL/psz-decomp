// FUN_020366e4 - readable. matched: src/arm9/FUN_020366e4.c
/* Emit a scaled footstep dust effect (ID 147) at the host's sampled ground contact position. */
#include <psz_stage_v4.h>

void StageFootstep_EmitEffect(StageFootstepHostV4 *host)
{
    VecFx32 step_pos;
    if (StageFootstep_GetPosV4(host, &step_pos)) {
        TechSpawnReqV4 req;
        VecFx32 uniform_vec;
        fx32 scale_val;
        TechSpawnReq_ResetDefaults(&req);
        req.effect_id = STAGE_FX_EFFECT_FOOTSTEP;
        req.pos = step_pos;
        scale_val = (*host->scale_desc)->uniform_scale;
        uniform_vec.x = scale_val;
        uniform_vec.y = scale_val;
        uniform_vec.z = scale_val;
        req.scale = uniform_vec;
        TechEffect_DispatchV4(&req, 0, 0);
    }
}
