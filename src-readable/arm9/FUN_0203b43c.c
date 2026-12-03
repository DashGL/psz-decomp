// FUN_0203b43c - readable. matched: src/arm9/FUN_0203b43c.c
/* Initialize a player actor on field spawn: reset combat/skills, equip gear, set movement radius, and spawn shadow effect. */
#include "psz_game_v9.h"

void Player_InitFieldSpawn(G9SpawnPlayerActor *actor)
{
    u32 rule_desc[5];
    VecFx32 shadow_pos;
    G9EffectSpawnDesc fx_desc;
    G9Player_ResetMotionState(actor);
    G9Player_InitCombatSub(actor);
    G9Player_InitSkillSub(actor);
    G9Player_EquipArmor(actor, actor->armor_rec, 1);
    G9Player_EquipWeapon(actor, actor->weapon_rec);
    G9GameFlow_CopyRuleDesc(rule_desc, g_G9GameFlowCtx);
    actor->move_radius = G9PartyRule_CheckMask(rule_desc, 0) ? G9_SPAWN_RADIUS_CITY : G9_SPAWN_RADIUS_FIELD;
    actor->action_state = G9_PLAYER_STATE_IDLE;
    actor->equip_slot = -1;
    G9Player_StartIdleAnim(actor, actor->chain_param, G9_PLAYER_IDLE_ANIM_MODE);
    actor->action_flags |= G9_PLAYER_FLAG_ACTIVE;
    if (G9Actor_IsVisible(actor->actor_id) == 1) {
        actor->action_flags &= ~G9_PLAYER_FLAG_HIDE_A;
        actor->action_flags &= ~G9_PLAYER_FLAG_HIDE_B;
    }
    if (g_G9ShadowFxMgr) {
        G9SpawnedEffectObj *shadow;
        G9EffectParam_Init(&fx_desc);
        vec3_set(&shadow_pos, actor->pos.x, actor->pos.y + G9_SHADOW_Y_OFFSET, actor->pos.z);
        fx_desc.pos = shadow_pos;
        fx_desc.effect_kind = G9_EFFECT_KIND_SHADOW;
        fx_desc.owner_id = actor->actor_id;
        actor->shadow_fx = G9_AS_SPAWNED_FX(G9Effect_Spawn(&fx_desc, 0, 0));
        shadow = actor->shadow_fx;
        if (shadow)
            shadow->flags &= ~G9_PLAYER_FLAG_HIDE_B;
    }
    actor->pending_slot = G9_PLAYER_SUBSTATE_NONE;
}
