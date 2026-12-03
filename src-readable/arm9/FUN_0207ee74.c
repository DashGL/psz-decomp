// FUN_0207ee74 - readable. matched: src/arm9/FUN_0207ee74.c
/* Initialize an expanding particle burst from tier scale tables and jitter its spawn position along the start-to-end span. */
#include "psz_game_v9.h"

void BurstParticleFx_Init(G9BurstParticleFx *fx, void *input, s32 tier, VecFx32 *start_pos, VecFx32 *end_pos)
{
    VecFx32 cur_pos, delta_vec, init_scale, temp_vec, final_pos;
    s32 low_scale, high_scale, off_x, off_y, off_z, rand_t;
    G9Effect_InitFromRequest(fx, input, 0);
    fx->end_frame = G9_BURST_LIFE_FRAMES * fx->frame_rate;
    low_scale = FX32_ONE;
    high_scale = FX32_ONE;
    if (tier >= 0 && tier < G9_TECH_TIER_COUNT) {
        low_scale = (g_G9BurstScaleLowTbl[tier] << FX32_SHIFT) / 10;
        high_scale = (g_G9BurstScaleHighTbl[tier] << FX32_SHIFT) / 10;
    }
    init_scale.x = low_scale;
    init_scale.y = low_scale;
    init_scale.z = low_scale;
    fx->scale = init_scale;
    fx->scale_step = (high_scale - low_scale) / G9_BURST_LIFE_FRAMES;
    cur_pos = fx->pos;
    if (G9Vec3_NotEqual(start_pos, &g_G9ZeroVec3))
        cur_pos = *start_pos;
    delta_vec.x = 0;
    delta_vec.y = 0;
    delta_vec.z = 0;
    if (G9Vec3_NotEqual(end_pos, &g_G9ZeroVec3)) {
        G9Vec3_Sub(&temp_vec, end_pos, &cur_pos);
        delta_vec = temp_vec;
    }
    off_x = G9_VOL_LOAD_S32(delta_vec.x);
    rand_t = G9Rng_NextInt(g_G9RngState64, G9_BURST_RAND_MAX);
    if (off_x)
        off_x = G9_FX_MUL_ROUND(off_x, rand_t);
    off_y = delta_vec.y;
    if (off_y)
        off_y = G9_FX_MUL_ROUND(off_y, G9Rng_NextInt(g_G9RngState64, G9_BURST_RAND_MAX));
    off_z = delta_vec.z;
    if (off_z)
        off_z = G9_FX_MUL_ROUND(off_z, rand_t);
    vec3_set(&final_pos, off_x + cur_pos.x, off_y + cur_pos.y, off_z + cur_pos.z);
    fx->pos = final_pos;
}
