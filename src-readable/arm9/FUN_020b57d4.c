// FUN_020b57d4 - readable. matched: src/arm9/FUN_020b57d4.c
/* Spawn two type-C burst combat effects (IDs 8..9, delay 100) offset forward from an actor. */
#include "psz_upper_v7.h"

void CombatBurst_SpawnTypeC(void *unused_ctx, s32 actor_id, s32 *burst_params, s32 speed_divisor)
{
    s32 timings[2];
    VecFx32 origin_pos;
    VecFx32 local_off;
    UpperActorCombat *actor_obj = CombatActor_GetById(actor_id);
    s32 rot_mtx[9];
    VecFx32 spawn_pos;
    s32 fx_desc[13];

    if (actor_obj) {
        u16 yaw_ang;
        s32 *timing_ptr;
        s32 burst_idx;
        vec3_copy(&origin_pos, &actor_obj->pos);
        local_off.x = 0;
        local_off.y = 0;
        local_off.z = UPPER_BURST_DIST_Z;
        yaw_ang = actor_obj->yaw_angle;
        MTX_Identity33_(rot_mtx);
        Mtx_RotY33(rot_mtx, g_SinCosTable[(yaw_ang >> 4) * 2], g_SinCosTable[(yaw_ang >> 4) * 2 + 1]);
        BurstFx_TransformOffset(&spawn_pos, &origin_pos, rot_mtx, &local_off);
        BurstFx_InitDesc(fx_desc);
        fx_desc[0] = actor_id;
        fx_desc[5] = burst_params[0];
        fx_desc[6] = burst_params[2];
        timing_ptr = timings;
        timing_ptr[0] = g_BurstTimingTable[11];
        timing_ptr[1] = g_BurstTimingTable[12];
        for (burst_idx = 0; burst_idx < 2; burst_idx++) {
            void *fx_obj;
            fx_desc[3] = burst_idx + UPPER_BURST_TYPE_BASE_B;
            fx_obj = BurstFx_Spawn(Upper7_DivS32(timing_ptr[burst_idx] << 12, speed_divisor), fx_desc, &spawn_pos, UPPER_FX_FOUR);
            if (fx_obj)
                BurstFx_Configure(fx_obj, UPPER_BURST_PARAM_C, 15, UPPER_BURST_SPEED_SCALE, UPPER_BURST_DELAY_C);
        }
    }
}
