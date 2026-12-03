// FUN_0207ddec - readable. matched: src/arm9/FUN_0207ddec.c
/* Initialize a randomized ground debris burst from tier tables, randomize rotation/X spread, and spawn child effect 33. */
#include "psz_game_v9.h"

void DebrisBurstFx_Init(G9DebrisBurstFx *fx, void *parent, s32 tier)
{
    s32 base_scale, scale_range, x_spread, rand_val;
    void *rng = g_G9RngState64;
    G9EffectSpawnDesc child_fx;
    VecFx32 scale_vec, shifted_pos, x_delta;
    G9Effect_InitFromRequest(fx, parent, 0);
    base_scale = FX32_ONE;
    scale_range = 0;
    fx->tier_param = 0;
    x_spread = 0;
    if (tier >= 0 && tier < G9_TECH_TIER_COUNT) {
        base_scale = (g_G9DebrisScaleBaseTbl[tier] << FX32_SHIFT) / 10;
        scale_range = (g_G9DebrisScaleRangeTbl[tier] << FX32_SHIFT) / 10;
        fx->tier_param = g_G9DebrisParamTbl[tier];
        x_spread = (g_G9DebrisSpreadTbl[tier] << FX32_SHIFT) / 10;
    }
    rand_val = G9Rng_NextInt(rng, G9_DEBRIS_LIFE_SPAN) + G9_DEBRIS_LIFE_MIN;
    fx->end_frame = rand_val * fx->frame_rate;
    fx->fade_step = G9_DEBRIS_FRAME_MAX / (rand_val - 5);
    fx->anim_frame = G9_DEBRIS_FRAME_MAX;
    rand_val = G9Rng_NextInt(rng, scale_range) + base_scale;
    scale_vec.x = rand_val;
    scale_vec.y = rand_val;
    scale_vec.z = rand_val;
    fx->scale = scale_vec;
    fx->rot_x = G9_AS_U16(G9Rng_NextInt(rng, G9_DEBRIS_TILT_SPAN) - G9_DEBRIS_TILT_HALF);
    G9Effect_RebuildMatrix(fx);
    fx->rot_y = G9_AS_U16(G9Rng_NextInt(rng, G9_DEBRIS_YAW_SPAN));
    G9Effect_RebuildMatrix(fx);
    fx->rot_z = G9_AS_U16(G9Rng_NextInt(rng, G9_DEBRIS_TILT_SPAN) - G9_DEBRIS_TILT_HALF);
    G9Effect_RebuildMatrix(fx);
    x_delta.x = G9Rng_NextInt(rng, x_spread * 2) - x_spread;
    x_delta.y = 0;
    x_delta.z = 0;
    G9Vec3_SubDelta(&shifted_pos, &fx->pos, &x_delta);
    fx->pos = shifted_pos;
    fx->step_counter = 0;
    fx->origin_pos = fx->pos;
    fx->flags |= G9_TECH_FLAG_ACTIVE;
    fx->anim_mode = 2;
    G9EffectParam_Init(&child_fx);
    child_fx.pos = fx->pos;
    child_fx.effect_kind = G9_DEBRIS_CHILD_FX_KIND;
    child_fx.owner_id = fx->owner_id;
    G9Effect_Spawn(&child_fx, tier, 0);
}
