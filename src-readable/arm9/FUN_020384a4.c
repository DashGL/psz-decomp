// FUN_020384a4 - readable. matched: src/arm9/FUN_020384a4.c
/* Look up a photon-art animation parameter entry for this PlayerActor's slot. */
#include <psz_player.h>

extern PlayerManager *g_PlayerManager;

PlayerPAAnimParam *PlayerBase_GetPAAnimEntry(PlayerActor *actor, u32 anim_slot)
{
    PlayerManager *player_mgr = g_PlayerManager;

    if (player_mgr)
        return PlayerManager_GetPAEntry(player_mgr, actor->slot_index, anim_slot);
    return 0;
}
