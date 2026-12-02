// FUN_0203e910 - readable. matched: src/arm9/FUN_0203e910.c
// Returns the 3D resource handle set for player slot (0..3) if PlayerManager is active.

#include <psz_player.h>

extern PlayerManager *g_PlayerManager;

PlayerResHandles *PlayerManager_GetSlotHandles(PlayerManager *mgr, u32 slot) {
    if (g_PlayerManager && slot < PLAYER_SLOT_COUNT)
        return &mgr->slot_handles[slot];
    return 0;
}
