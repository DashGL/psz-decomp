// FUN_020762ec - readable. matched: src/arm9/FUN_020762ec.c
/* Spawn a stage effect object by descriptor mode, apply computed transform and uniform scale, and set option flags. */
#include "psz_game_v8.h"

void StageFx_SpawnAndPlace(void *owner, G8SpawnEffectRequest *req)
{
    G8SpawnedEffectObj *fx_obj;
    G8SpawnEffectDesc *fx_desc = req->desc;
    if (!fx_desc->spawn_mode) {
        G8SpawnEffectInitBuf init_buf;
        G8EffectInitBuf_Reset(&init_buf);
        init_buf.effect_id = fx_desc->effect_id;
        fx_obj = G8Effect_SpawnFromInitBuf(&init_buf, 0, 0);
    } else
        fx_obj = G8StageFx_GetInstance(owner, G8StageFx_AllocHandle(owner, fx_desc->effect_id, 0, 0));
    if (fx_obj) {
        VecFx32 spawn_pos;
        MtxFx33 spawn_rot;
        VecFx32 scale_vec;
        G8StageFx_ComputeTransform(owner, fx_desc, &spawn_pos, &spawn_rot);
        fx_obj->pos = spawn_pos;
        fx_obj->rot_mtx = spawn_rot;
        vec3_set(&scale_vec, fx_desc->uniform_scale, fx_desc->uniform_scale, fx_desc->uniform_scale);
        fx_obj->scale = scale_vec;
        {
            char opt_flags = fx_desc->option_flags;
            G8StageFx_SetProperty(fx_obj, G8_EFFECT_OPT_PROP_A, G8_SELECT_BOOL(opt_flags & 1));
            G8StageFx_SetProperty(fx_obj, G8_EFFECT_OPT_PROP_B, G8_SELECT_BOOL(opt_flags & 2));
        }
    }
}
