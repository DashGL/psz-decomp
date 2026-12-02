// FUN_0203f1f0 - readable. matched: src/arm9/FUN_0203f1f0.c
// Returns the Photon Blast 3D resource handle set for player slot (0..3) if PlayerManager is active.

#include <psz_player.h>

extern PlayerManager *g_PlayerManager;

PlayerPBHandles *PlayerManager_GetPBHandles(PlayerManager *mgr, u32 slot) {
    if (g_PlayerManager && slot < PLAYER_SLOT_COUNT)
        return &mgr->pb_handles[slot];
    return 0;
}
