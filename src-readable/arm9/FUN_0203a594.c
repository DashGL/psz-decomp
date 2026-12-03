// FUN_0203a594 - readable. matched: src/arm9/FUN_0203a594.c
/* Decrement a player's invulnerability/aura countdown, spawn aura effects while active, and terminate when it reaches zero. */
#include "psz_game_v9.h"

void Player_StepInvulnAura(G9AuraTimerPlayer *actor)
{
    G9EffectSpawnDesc dual_desc, single_desc;
    VecFx32 pos_a, pos_b;
    G9PartySlotState *slot_state;
    if (actor->invuln_timer <= 0)
        return;
    slot_state = G9_AS_PARTY_SLOT_STATE(G9PartySlot_GetState(actor->actor_id));
    if (slot_state && G9_ENUM_BOOL(slot_state->active_flag == 0))
        actor->invuln_timer = 0;
    else
        actor->invuln_timer--;
    if (G9CharRes_IsSlotLoaded(actor->res_slot_idx) && !actor->aura_fx) {
        if (G9_ENUM_BOOL(actor->action_flags & G9_PLAYER_FLAG_DUAL_AURA)) {
            G9EffectParam_Init(&dual_desc);
            dual_desc.effect_kind = G9_EFFECT_KIND_BUFF_AURA;
            dual_desc.owner_id = actor->actor_id;
            vec3_copy(&pos_a, &actor->prev_pos);
            dual_desc.pos = pos_a;
            if (actor->aura_tick_count == 0) {
                G9Effect_Spawn(&dual_desc, 0, 0);
                G9Effect_Spawn(&dual_desc, 0, 1);
            }
            actor->aura_tick_count++;
        } else {
            G9EffectParam_Init(&single_desc);
            single_desc.effect_kind = G9_EFFECT_KIND_BUFF_AURA;
            single_desc.owner_id = actor->actor_id;
            vec3_copy(&pos_b, &actor->prev_pos);
            single_desc.pos = pos_b;
            actor->aura_fx = G9Effect_Spawn(&single_desc, 0, 4);
            if (actor->aura_fx)
                G9Effect_SetDoneCallback(actor->aura_fx, G9Player_OnAuraFxDone, actor, 0);
            if (G9_ENUM_BOOL(actor->action_flags & G9_PLAYER_FLAG_AURA_SFX) && actor->aura_tick_count == 0)
                G9Sound_PlayAtScreenPos(G9_SFX_AURA_BANK, G9_SFX_AURA_ID, 0, 0, -1);
            actor->aura_tick_count++;
        }
    }
    if (!actor->invuln_timer)
        G9Player_EndInvulnTimer(actor);
}
