// FUN_020b5460 - readable. matched: src/arm9/FUN_020b5460.c
/* Spawn three type-A burst combat effects (IDs 11..13, delay 20) offset forward from an actor. */
#include "psz_upper_v7.h"

void CombatBurst_SpawnTypeA(void *unused_ctx, s32 actor_id, s32 *burst_params, s32 speed_divisor)
{
    UpperActorCombat *actor_obj = CombatActor_GetById(actor_id);
    VecFx32 origin_pos, local_off;
    s32 rot_mtx[9];
    VecFx32 spawn_pos;
    s32 yaw_ang = 0;
    s32 fx_desc[13];
    UpperVec3 timing_vec;
    s32 burst_idx;
    if (!actor_obj)
        return;
    vec3_copy(&origin_pos, &actor_obj->pos);
    local_off.x = 0;
    local_off.y = 0;
    local_off.z = UPPER_BURST_DIST_Z;
    yaw_ang = actor_obj->yaw_angle;
    MTX_Identity33_(rot_mtx);
    Mtx_RotY33(rot_mtx, g_SinCosTableAlt[(yaw_ang >> 4) * 2], g_SinCosTableAlt[(yaw_ang >> 4) * 2 + 1]);
    BurstFx_TransformOffset(&spawn_pos, &origin_pos, rot_mtx, &local_off);
    BurstFx_InitDesc(fx_desc);
    fx_desc[0] = actor_id;
    fx_desc[5] = burst_params[0];
    fx_desc[6] = burst_params[2];
    timing_vec = g_BurstTimingVecA;
    for (burst_idx = 0; burst_idx < 3; burst_idx++) {
        void *fx_obj;
        fx_desc[3] = burst_idx + UPPER_BURST_TYPE_BASE_A;
        fx_obj = BurstFx_Spawn((UPPER7_VEC3_AT(timing_vec, burst_idx) << 12) / speed_divisor, fx_desc, &spawn_pos, UPPER_FX_FOUR);
        if (fx_obj)
            BurstFx_Configure(fx_obj, UPPER_BURST_PARAM_A, 15, UPPER_BURST_SPEED_SCALE, UPPER_BURST_DELAY_A);
    }
}
