// FUN_020959f8 - readable. matched: src/arm9/FUN_020959f8.c
/* Revive an incapacitated player actor to full or 5% HP and refresh the HP bar on full restore. */
#include <psz_ui_v4.h>

void NetPlayerActor_ReviveOrRestoreHp(NetPlayerActor *actor, s32 restore_mode)
{
    if (restore_mode == NET_PLAYER_REVIVE_FULL) {
        if (PlayerActor_IsIncapacitated(actor)) {
            actor->status_flags &= ~NET_PLAYER_FLAG_DOWN;
            actor->status_flags &= ~NET_PLAYER_FLAG_LOCKED;
            actor->actor_state = 0;
        }
        actor->current_hp = actor->max_hp;
        PlayerHpBar_Refresh(actor->hp_bar_state);
    } else if (restore_mode == NET_PLAYER_REVIVE_PARTIAL && PlayerActor_IsIncapacitated(actor)) {
        actor->status_flags &= ~NET_PLAYER_FLAG_DOWN;
        actor->status_flags &= ~NET_PLAYER_FLAG_LOCKED;
        actor->current_hp = actor->max_hp / NET_PLAYER_REVIVE_HP_DIVISOR;
        actor->actor_state = 0;
    }
}
