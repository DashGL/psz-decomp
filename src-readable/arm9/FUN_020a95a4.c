// FUN_020a95a4 - readable. matched: src/arm9/FUN_020a95a4.c
/* Apply a timed primary status effect to the active HUD player member. */
#include <psz_ui_v2.h>

void PlayerCond_ApplyPrimaryEffect(s32 cond_kind, u32 duration_units)
{
    PlayerHudOwner *hud_owner = g_PlayerHudOwnerPtr;

    if (hud_owner) {
        s32 member_id = hud_owner->active_member_idx;
        s32 effect_id = PlayerCond_ResolveEffectId(cond_kind);

        BattleParty_ApplyTimedStatus(member_id, member_id, PLAYER_COND_PRIMARY_KIND,
                                     effect_id, duration_units * PLAYER_COND_DURATION_SCALE);
    }
}
