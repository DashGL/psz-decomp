// FUN_0203eee4 - readable. matched: src/arm9/FUN_0203eee4.c
// Unregisters all 22 animation handles and deletes the animation NARC for a player slot.

#include <psz_player.h>

extern "C" {
extern void *g_ResMgr;

void PlayerManager_UnloadAnimSlot(PlayerManager *mgr, int slot) {
    void *res_mgr = g_ResMgr;
    if (res_mgr) {
        for (int i = 0; i < PLAYER_ANIM_COUNT; i++) {
            if (mgr->slot_handles[slot].anim_ids[i] != PLAYER_HANDLE_NONE) {
                ResMgr_UnregisterAnim(res_mgr, mgr->slot_handles[slot].anim_ids[i]);
                mgr->slot_handles[slot].anim_ids[i] = PLAYER_HANDLE_NONE;
            }
        }
    }
    mgr->pa_tables[slot] = 0;
    if (mgr->anim_narc_slots[slot]) {
        delete mgr->anim_narc_slots[slot];
        mgr->anim_narc_slots[slot] = 0;
    }
}
}
