// FUN_0203666c - readable. matched: src/arm9/FUN_0203666c.c
/* Reset a 25-word tech spawn request structure to identity transform and default sentinel handles. */
#include <psz_stage_v4.h>

TechSpawnReqV4 *TechSpawnReq_ResetDefaults(TechSpawnReqV4 *req)
{
    s32 slot_idx;
    req->model_id = STAGE_V4_U16_NONE;
    req->sub_id = STAGE_V4_U16_NONE;
    for (slot_idx = 0; slot_idx < STAGE_ANIM_SLOT_MAX; slot_idx++)
        req->anim_ids[slot_idx] = STAGE_V4_U16_NONE;
    req->bank_a = STAGE_V4_HANDLE_NONE;
    req->bank_b = STAGE_V4_HANDLE_NONE;
    req->anim_speed = FX32_ONE;
    req->flags = 0;
    vec3_set(&req->pos, 0, 0, 0);
    vec3_set(&req->scale, FX32_ONE, FX32_ONE, FX32_ONE);
    req->rot_x = 0;
    req->rot_y = 0;
    req->rot_z = 0;
    req->rot_pad = 0;
    req->extra_handles[0] = STAGE_V4_HANDLE_NONE;
    req->extra_handles[1] = STAGE_V4_HANDLE_NONE;
    req->extra_handles[2] = STAGE_V4_HANDLE_NONE;
    req->extra_handles[3] = STAGE_V4_HANDLE_NONE;
    req->user_param = 0;
    req->flags |= STAGE_FX_FLAG_LOCKED;
    req->effect_id = STAGE_FX_EFFECT_DEFAULT;
    req->owner_id = STAGE_V4_HANDLE_NONE;
    req->duration = 0;
    req->tail_flag = 0;
    return req;
}
