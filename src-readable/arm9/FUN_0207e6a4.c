// FUN_0207e6a4 - readable. matched: src/arm9/FUN_0207e6a4.c
/* Initialize a spread hazard projectile with tier-based speed, randomized lifetime, pitch/yaw spread, and zero scale. */
#include "psz_game_v8.h"

void HazardProj_InitSpread(G8HazardProjectile *proj, void *src, int arg_n)
{
    int tier, base_spd, spd_range, pitch_lim, yaw_lim;
    G8HazardParam6 param_copy, param_raw;
    VecFx32 zero_scale;
    G8HazardProj_BaseInit(proj, src, arg_n, 1, 5);
    proj->active_mode = 1;
    base_spd = FX32_ONE;
    spd_range = 0;
    pitch_lim = 0;
    yaw_lim = 0;
    tier = proj->tier_kind;
    if (tier >= 0 && tier < 3) {
        base_spd = (g_G8ProjSpeedBase[tier] << FX32_SHIFT) / 10;
        spd_range = (g_G8ProjSpeedRange[tier] << FX32_SHIFT) / 10;
        pitch_lim = g_G8ProjPitchSpread[tier];
        yaw_lim = g_G8ProjYawSpread[tier];
    }
    proj->speed_divisor += G8Rng_NextRangeU32(g_G8RngState_Dat, 20) - 20;
    G8HazardProj_LookupParam(&param_raw, 1, proj->sub_id, 1);
    param_copy = param_raw;
    {
        int steps = (proj->unit_time * param_copy.bytes[2]) / proj->speed_divisor;
        proj->lifetime = 3 * (steps * proj->unit_time);
    }
    proj->launch_speed = base_spd + G8Rng_NextRangeU32(g_G8RngState_Dat, spd_range);
    zero_scale.x = 0;
    zero_scale.y = 0;
    zero_scale.z = 0;
    proj->scale = zero_scale;
    proj->pitch_angle = 16384 - G8_AS_U16(G8Rng_NextRangeU32(g_G8RngState_Dat, 2 * pitch_lim));
    {
        u16 yaw_off = G8_AS_U16(-yaw_lim + G8Rng_NextRangeU32(g_G8RngState_Dat, 2 * yaw_lim));
        proj->yaw_angle = yaw_off + proj->base_yaw;
    }
    proj->state_17c = 8;
    proj->render_layer = 2;
}
