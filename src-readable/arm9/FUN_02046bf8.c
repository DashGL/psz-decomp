// FUN_02046bf8 - readable. matched: src/arm9/FUN_02046bf8.c
/* Build a default 21-word combat effect request from a 7-halfword asset key and spawn it. */
#include <psz_stage_v4.h>

void *CombatFx_CreateFromKey(const CombatFxKeyV4 *key)
{
    CombatFxReqV4 req;
    s32 slot_idx;
    CombatFxReq_InitV4(&req);
    req.bank_a = STAGE_V4_HANDLE_NONE;
    req.bank_b = STAGE_V4_HANDLE_NONE;
    req.anim_speed = FX32_ONE;
    req.flags = 0;
    vec3_set(&req.pos, 0, 0, 0);
    vec3_set(&req.scale, FX32_ONE, FX32_ONE, FX32_ONE);
    req.rot_x = 0;
    req.rot_y = 0;
    req.rot_z = 0;
    req.rot_pad = 0;
    req.extra_handles[0] = STAGE_V4_HANDLE_NONE;
    req.extra_handles[1] = STAGE_V4_HANDLE_NONE;
    req.extra_handles[2] = STAGE_V4_HANDLE_NONE;
    req.extra_handles[3] = STAGE_V4_HANDLE_NONE;
    req.user_param = 0;
    req.flags |= STAGE_FX_FLAG_LOCKED;
    req.model_id = key->model_id;
    req.sub_id = key->sub_id;
    for (slot_idx = 0; slot_idx < STAGE_ANIM_SLOT_MAX; slot_idx++)
        req.anim_ids[slot_idx] = key->anim_ids[slot_idx];
    return FxNodeSubA_CreateV4(&req);
}
