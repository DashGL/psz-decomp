// FUN_0203ef7c - readable. matched: src/arm9/FUN_0203ef7c.c
// Returns 1 if any of the 4 player animation NARC slots currently has an async load in progress.

#include <psz_player.h>

int PlayerManager_IsAnyAnimLoading(PlayerManager *mgr) {
    int slot;
    for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++) {
        NARCArchive *arc = mgr->anim_narc_slots[slot];
        if (arc && arc->state == NARC_STATE_LOADING) {
            return 1;
        }
    }
    return 0;
}
