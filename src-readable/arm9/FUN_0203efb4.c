// FUN_0203efb4 - readable. matched: src/arm9/FUN_0203efb4.c
// Returns the 0x98-byte PA animation parameter entry for player slot (0..3) and anim index (0..21).

#include <psz_player.h>

PlayerPAAnimParam *PlayerManager_GetPAEntry(PlayerManager *mgr, int slot, int anim_idx) {
    if (slot >= 0 && slot < PLAYER_SLOT_COUNT && anim_idx >= 0 && anim_idx < PLAYER_ANIM_COUNT && mgr->pa_tables[slot])
        return &mgr->pa_tables[slot][anim_idx];
    return 0;
}
