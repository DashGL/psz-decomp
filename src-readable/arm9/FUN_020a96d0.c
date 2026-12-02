// FUN_020a96d0 - readable. matched: src/arm9/FUN_020a96d0.c
/* Extend the active HUD player member's status duration by seconds converted to 30fps frames. */
#include <psz_ui_v2.h>

void PlayerCond_ExtendDuration(u32 seconds)
{
    PlayerHudOwner *hud_owner = g_PlayerHudOwnerPtr;

    if (hud_owner)
        BattleParty_ExtendStatusTimer(hud_owner->active_member_idx,
                                      PLAYER_COND_FRAMES_PER_SEC * seconds);
}
