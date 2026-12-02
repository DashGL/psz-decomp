// FUN_020a9684 - readable. matched: src/arm9/FUN_020a9684.c
/* Trigger the default instant heal/buff effect on the active HUD player member. */
#include <psz_ui_v2.h>

void PlayerCond_TriggerInstantBuff(void)
{
    PlayerHudOwner *hud_owner = g_PlayerHudOwnerPtr;

    if (hud_owner) {
        u32 member_id = hud_owner->active_member_idx;
        u32 effect_id = PlayerCond_ResolveEffectId(PLAYER_COND_PRIMARY_KIND);

        BattleParty_ApplyHealEffect(member_id, member_id, effect_id);
    }
}
