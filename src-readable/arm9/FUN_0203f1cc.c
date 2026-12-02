// FUN_0203f1cc - readable. matched: src/arm9/FUN_0203f1cc.c
// Returns 1 if the Photon Blast NARC for player slot (0..3) is mounted and ready.

#include <psz_player.h>

int PlayerManager_IsPBMounted(PlayerManager *mgr, int slot) {
    if (slot >= 0 && slot < PLAYER_SLOT_COUNT && mgr->pb_narc_slots[slot] && mgr->pb_narc_slots[slot]->state == NARC_STATE_MOUNTED) {
        return 1;
    }
    return 0;
}
