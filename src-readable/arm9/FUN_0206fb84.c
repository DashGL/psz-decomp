// FUN_0206fb84 - readable. matched: src/arm9/FUN_0206fb84.c
/* Apply knockdown HP damage to a player actor, trigger knockdown anim 8, invulnerability window, SFX 23, and popup. */
#define G9_SELF_0206FB84
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_ApplyKnockdownHit(G9KnockdownPlayer *actor, s32 delta_hp)
{
    G9Vec3Union popup_pos;
    G9DamagePopupEvt dmg_evt;
    G9ReviveBaseStats *base_stats = &actor->base_stats;
    s32 next_hp = actor->cur_hp + delta_hp;
    if (next_hp < 0)
        next_hp = 0;
    else if (next_hp > base_stats->max_hp)
        next_hp = base_stats->max_hp;
    actor->cur_hp = G9_AS_U16(next_hp);
    if (!G9Player_CanTakeHit(actor)
        || G9_ENUM_BOOL(actor->action_flags & G9_PLAYER_FLAG_SUPER_ARMOR)
        || G9Player_IsActionBlocked(actor)
        || G9Actor_HasActiveBuff(actor)
        || G9Player_IsInvincible(actor))
        return;
    if (actor->action_state == 0xf || actor->action_state == 0xc) {
        G9Vec3_Copy(&actor->pos, &actor->prev_pos);
        if (actor->model_obj)
            G9Model_SetWorldPos(actor->model_obj, actor->pos.x, actor->pos.y, actor->pos.z);
    }
    actor->OnFlinchStart();
    G9NetEvent_Dispatch(1, G9_AS_VOID_PTR(G9Player_OnStandardHit), G9_AS_U32(actor), 0);
    if (G9Player_PlayActionAnim(actor, G9_PLAYER_KNOCKDOWN_ANIM, G9_AS_U32(actor->flinch_param), 0)) {
        actor->OnFlinchStart();
        G9Player_ResetComboState(actor, 0);
        G9PartyHud_NotifyKnockdown(actor->actor_id, 1);
        actor->action_flags |= 1;
        actor->action_flags |= G9_PLAYER_FLAG_SUPER_ARMOR;
        actor->StartInvulnWindow(G9_PLAYER_KNOCKDOWN_TIMER, 0, 0);
        G9Sound_PlayAtScreenPos(1, G9_SFX_KNOCKDOWN_ID, 0, 0, -1);
        if (G9Actor_IsVisible(G9_AS_U32(actor->actor_id)) == 1 && delta_hp) {
            popup_pos = actor->pos;
            popup_pos.y = FX32_ONE;
            G9DamageEvt_Init(&dmg_evt);
            dmg_evt.evt_kind = 0;
            dmg_evt.timer = G9_PLAYER_DMG_EVT_TIMER;
            dmg_evt.amount = -delta_hp;
            G9Vec3_Copy(&dmg_evt.pos, &popup_pos);
            G9WorldEventMgr_Push(G9WorldEventMgr_GetInstance(), &dmg_evt);
        }
        actor->action_state = G9_PLAYER_STATE_KNOCKDOWN;
    }
}

#ifdef __cplusplus
}
#endif
