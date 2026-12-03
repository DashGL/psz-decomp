// FUN_0206f3f4 - readable. matched: src/arm9/FUN_0206f3f4.c
/* Apply an HP delta to a player actor, clamp to [0, max_hp], trigger flinch animation, spawn damage popup, and schedule hit callback. */
#define G9_SELF_0206F3F4
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_ApplyDamageOrHeal(G9DamageablePlayer *actor, s32 delta_hp, s32 allow_flinch, s32 knockback)
{
    G9ReviveBaseStats *base_stats = &actor->base_stats;
    s32 next_hp = actor->cur_hp + delta_hp;
    if (next_hp < 0)
        next_hp = 0;
    else if (next_hp > base_stats->max_hp)
        next_hp = base_stats->max_hp;
    actor->cur_hp = G9_AS_U16(next_hp);
    if (G9Player_CanTakeHit(actor)) {
        if (allow_flinch && G9_IS_FALSE(actor->action_flags & G9_PLAYER_FLAG_SUPER_ARMOR)
            && !G9Actor_HasActiveBuff(actor) && !G9Player_IsActionBlocked(actor) && !G9Player_IsInvincible(actor)) {
            s32 cur_state = actor->action_state;
            if (cur_state == 0xf || cur_state == 0xc) {
                G9Vec3_Copy(&actor->pos, &actor->prev_pos);
                if (actor->model_obj)
                    G9Model_SetWorldPos(actor->model_obj, actor->pos.x, actor->pos.y, actor->pos.z);
            }
            if (G9Player_PlayActionAnim(actor, G9_PLAYER_FLINCH_ANIM, G9_AS_U32(actor->flinch_param), 0)) {
                actor->OnFlinchStart();
                G9Player_ResetComboState(actor, 0);
                actor->action_state = G9_PLAYER_STATE_FLINCH;
                G9DamageNumMgr_ClearOwner(G9DamageNumMgr_GetInstance(), actor->actor_id);
            }
        }
        {
            VecFx32 popup_pos = actor->prev_pos;
            G9DamagePopupEvt dmg_evt;
            popup_pos.y = FX32_ONE;
            G9DamageEvt_Init(&dmg_evt);
            dmg_evt.evt_kind = 0;
            dmg_evt.timer = G9_PLAYER_DMG_EVT_TIMER;
            dmg_evt.amount = -delta_hp;
            G9Vec3_Copy(&dmg_evt.pos, &popup_pos);
            G9WorldEventMgr_Push(G9WorldEventMgr_GetInstance(), &dmg_evt);
        }
        if (knockback) {
            G9Player_SetHitCallback(actor, 0);
            G9NetEvent_Dispatch(1, G9_AS_VOID_PTR(G9Player_OnKnockbackHit), G9_AS_U32(actor), 0);
        } else {
            G9Player_SetHitCallback(actor, 0);
            G9NetEvent_Dispatch(1, G9_AS_VOID_PTR(G9Player_OnStandardHit), G9_AS_U32(actor), 0);
        }
        G9Player_SetHitFlash(actor, 1);
    }
}

#ifdef __cplusplus
}
#endif
