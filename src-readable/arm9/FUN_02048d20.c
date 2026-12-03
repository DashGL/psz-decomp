// FUN_02048d20 - readable. matched: src/arm9/FUN_02048d20.c
/* Spawn a technique projectile (or 3-way spread for type 10) with duration/fast-cast scaling and optional hit flag. */
#include "psz_game_v9.h"

void *Effect_SpawnTechProjectile(s32 proj_type, const VecFx32 *origin, u32 heading, u32 owner_id,
                                 u32 sub_arg, u32 extra_param, s32 duration, s32 fast_cast)
{
    G9ProjSpawnDesc main_desc, left_desc, right_desc;
    G9SpawnedEffectObj *spawned;
    s32 mark_flag;
    G9EffectParam_Init(&main_desc);
    if (proj_type == G9_PROJ_TYPE_ALT_A)
        main_desc.fx_kind = G9_PROJ_FX_KIND_ALT_A;
    else if (proj_type == G9_PROJ_TYPE_ALT_B)
        main_desc.fx_kind = G9_PROJ_FX_KIND_ALT_B;
    else
        main_desc.fx_kind = G9_PROJ_FX_KIND_DEFAULT;
    G9EffectDesc_LoadPreset(&main_desc, main_desc.fx_kind);
    if (duration > 0)
        main_desc.life_ticks = duration / main_desc.step_rate;
    main_desc.pos = *origin;
    main_desc.heading = G9_AS_U16(heading);
    main_desc.owner_id = owner_id;
    main_desc.extra_param = extra_param;
    if (fast_cast) {
        main_desc.step_rate = main_desc.step_rate / G9_PROJ_FAST_DIV;
        main_desc.life_ticks *= G9_PROJ_FAST_DIV;
    }
    mark_flag = 0;
    if (G9_AS_U32(proj_type - G9_PROJ_MARK_MIN_TYPE) <= G9_PROJ_MARK_SPAN)
        mark_flag = 1;
    if (proj_type == G9_PROJ_TYPE_SPREAD) {
        G9EffectDesc_Copy(&left_desc, &main_desc);
        left_desc.heading = G9_AS_U16(heading + G9_PROJ_SPREAD_ANGLE);
        spawned = G9_AS_SPAWNED_FX(G9Effect_Spawn(&left_desc, proj_type, G9_AS_S32(sub_arg)));
        if (spawned && mark_flag)
            spawned->flags |= G9_PROJ_FLAG_MARKED;
        G9EffectDesc_Copy(&right_desc, &main_desc);
        right_desc.heading = G9_AS_U16(heading - G9_PROJ_SPREAD_ANGLE);
        spawned = G9_AS_SPAWNED_FX(G9Effect_Spawn(&right_desc, proj_type, G9_AS_S32(sub_arg)));
        if (spawned && mark_flag)
            spawned->flags |= G9_PROJ_FLAG_MARKED;
    }
    spawned = G9_AS_SPAWNED_FX(G9Effect_Spawn(&main_desc, proj_type, G9_AS_S32(sub_arg)));
    if (spawned && mark_flag)
        spawned->flags |= G9_PROJ_FLAG_MARKED;
    return spawned;
}
