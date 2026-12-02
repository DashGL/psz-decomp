// FUN_0204da50 - readable. matched: src/arm9/FUN_0204da50.c
/* Initialize a 21-word combat effect request header to identity transform and sentinel handles. */
#include <psz_stage_v4.h>

CombatFxReqV4 *CombatFxReq_ResetBasic(CombatFxReqV4 *req)
{
    CombatFxReq_InitV4(req);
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
    return req;
}
