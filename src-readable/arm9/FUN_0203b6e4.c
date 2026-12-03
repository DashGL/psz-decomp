// FUN_0203b6e4 - readable. matched: src/arm9/FUN_0203b6e4.c
/* Trigger a player revive visual/audio burst when visible and refill current HP and PP to maximum. */
#include "psz_game_v9.h"

void Player_TriggerReviveBurst(G9ReviveActor *actor)
{
    VecFx32 burst_pos;
    G9EffectSpawnDesc fx_desc;
    G9WorldEventEntry world_evt;
    if (G9Actor_IsVisible(actor->actor_id) == 1) {
        VecFx32 prev_pos, cur_pos;
        s16 screen_pos[2];
        burst_pos = actor->pos;
        burst_pos.y = FX32_ONE;
        world_evt.event_type = -1;
        world_evt.timer = G9_WORLD_EVT_REVIVE_TIMER;
        world_evt.value = 0;
        world_evt.param_a = 0;
        world_evt.param_b = 0;
        world_evt.param_c = G9_WORLD_EVT_REVIVE_PARAM;
        world_evt.event_type = G9_WORLD_EVT_REVIVE;
        G9Vec3_Copy(&world_evt.position, &burst_pos);
        G9WorldEventMgr_Push(G9WorldEventMgr_GetInstance(), &world_evt);
        vec3_copy(&prev_pos, &actor->prev_pos);
        prev_pos.y = FX32_ONE;
        G9EffectParam_Init(&fx_desc);
        fx_desc.effect_kind = G9_EFFECT_KIND_REVIVE;
        fx_desc.owner_id = actor->actor_id;
        fx_desc.pos = prev_pos;
        fx_desc.flags |= G9_EFFECT_FLAG_REVIVE_BIT;
        actor->revive_fx = G9Effect_Spawn(&fx_desc, 0, 0);
        if (actor->revive_fx)
            G9Effect_SetDoneCallback(actor->revive_fx, G9Player_OnReviveFxDone, actor, 0);
        vec3_copy(&cur_pos, &actor->pos);
        G9ScreenProj_Project(screen_pos, G9ScreenProj_GetInstance(), &cur_pos, 1);
        G9Sound_PlayAtScreenPos(0, G9_SFX_REVIVE_ID, screen_pos[0], screen_pos[1], -1);
    }
    {
        G9ReviveBaseStats *base_stats = &actor->base_stats;
        u16 *cur_stats = actor->cur_hp_pp;
        cur_stats[0] = base_stats->max_hp;
        cur_stats[1] = base_stats->max_pp;
    }
}
