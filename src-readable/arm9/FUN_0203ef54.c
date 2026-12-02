// FUN_0203ef54 - readable. matched: src/arm9/FUN_0203ef54.c
// Returns 1 if the animation NARC for player slot (0..3) is mounted and ready.

#include <psz_player.h>

int PlayerManager_IsAnimSlotMounted(PlayerManager *mgr, int slot) {
    if (slot >= 0 && slot < PLAYER_SLOT_COUNT && mgr->anim_narc_slots[slot] && mgr->anim_narc_slots[slot]->state == NARC_STATE_MOUNTED) {
        return 1;
    }
    return 0;
}
