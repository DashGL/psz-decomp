// FUN_020368b0 - readable. matched: src/arm9/FUN_020368b0.c
/* Spawn a footstep or landing surface effect at the queried foot height with optional local screen-space SFX. */
#define G9_SELF_020368B0
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Actor_SpawnFootstepEffect(G9FootstepActor *actor, s32 foot_idx, s32 step_type, s32 action_kind, s32 is_local)
{
    G9EffectSpawnDescU fx_desc;
    VecFx32 player_pos;
    G9Vec3Union step_pos;
    s32 sfx_bank, sfx_id;
    if (step_type < 0 || step_type >= G9_FOOTSTEP_TYPE_COUNT)
        return;
    u32 fx_kind = g_G9FootstepFxTable[step_type];
    if (step_type == G9_FOOTSTEP_TYPE_SPLASH) {
        sfx_bank = G9_SFX_SPLASH_BANK;
        sfx_id = G9_SFX_SPLASH_ID;
    } else
        G9Actor_ResolveFootstepSfx(actor, G9Actor_GetSurfaceType(actor), action_kind, &sfx_bank, &sfx_id);
    {
        s32 sfx_allowed = G9_ENUM_BOOL(action_kind == 0 || action_kind == 3);
        is_local = G9_ENUM_BOOL(is_local && sfx_allowed);
    }
    G9FootColEntry *col_entry = G9_AS_FOOT_COL_ENTRY(G9Actor_GetFootColEntry(actor, foot_idx));
    if (!col_entry)
        return;
    void *col_handle = G9ColMgr_GetHandle(G9ColMgr_GetInstance(), col_entry->col_handle_id, 0);
    if (!col_handle)
        return;
    {
        G9TargetPlayerObj *local_player;
        if (is_local && (local_player = G9_AS_TARGET_PLAYER(g_G9LocalPlayer))) {
            s16 screen_pos[2];
            vec3_copy(&player_pos, &local_player->pos);
            G9ScreenProj_Project(screen_pos, G9ScreenProj_GetInstance(), &player_pos, 0);
            G9Sound_PlayAtScreenPos(sfx_bank, sfx_id, screen_pos[0], screen_pos[1], -1);
            sfx_id = -1;
        }
    }
    {
        fx32 foot_height;
        G9ColHandle_GetPosition(col_handle, &step_pos);
        actor->QueryFootHeight(foot_idx, &foot_height);
        step_pos.y = foot_height;
    }
    G9EffectParam_Init(&fx_desc);
    fx_desc.pos = step_pos;
    if (sfx_id >= 0) {
        fx_desc.param_a = G9_AS_U32(sfx_bank);
        fx_desc.param_b = G9_AS_U32(sfx_id);
        fx_desc.param_c = ~0u;
    }
    fx_desc.effect_kind = fx_kind;
    G9Effect_Spawn(&fx_desc, 0, 0);
}

#ifdef __cplusplus
}
#endif
