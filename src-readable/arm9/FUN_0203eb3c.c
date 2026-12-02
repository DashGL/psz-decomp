// FUN_0203eb3c - readable. matched: src/arm9/FUN_0203eb3c.c
// Returns one of the two resident 99_always.narc animation handles, or 0xffff if out of range.

#include <psz_player.h>

u32 PlayerManager_GetAlwaysAnimHandle(PlayerManager *mgr, int index) {
    if (index >= 0 && index < PLAYER_ALWAYS_ANIM_COUNT)
        return mgr->always_anim_handles[index];
    return PLAYER_HANDLE_NONE;
}
