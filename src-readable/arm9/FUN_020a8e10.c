// FUN_020a8e10 - readable. matched: src/arm9/FUN_020a8e10.c
/* Trigger the weapon FX update for the currently active HUD player member if present. */
#include <psz_ui_v2.h>

s32 PlayerHud_TriggerActiveActor(void)
{
    PlayerHudOwner *hud_owner = g_PlayerHudOwnerPtr;

    if (hud_owner)
        PlayerHud_TriggerActorByIndex(hud_owner->active_member_idx);
    return 0;
}
