// FUN_020a96a8 - readable. matched: src/arm9/FUN_020a96a8.c
/* Trigger the default revive/special buff effect on the active HUD player member. */
#include <psz_ui_v2.h>

void PlayerCond_TriggerSpecialBuff(void)
{
    PlayerHudOwner *hud_owner = g_PlayerHudOwnerPtr;

    if (hud_owner) {
        s32 member_id = hud_owner->active_member_idx;
        s32 effect_id = PlayerCond_ResolveEffectId(PLAYER_COND_PRIMARY_KIND);

        BattleParty_ApplyReviveEffect(member_id, member_id, effect_id, PLAYER_COND_REVIVE_ARG);
    }
}
