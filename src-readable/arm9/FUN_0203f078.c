// FUN_0203f078 - readable. matched: src/arm9/FUN_0203f078.c
// Unregisters the Photon Blast model/animation handles and deletes the PB NARC for a player slot.

#include <psz_player.h>

extern "C" {
extern void *g_ResMgr;

void PlayerManager_UnloadPhotonBlast(PlayerManager *mgr, int slot) {
    void *res_mgr = g_ResMgr;
    PlayerNarcSlot *pb_narc;
    if (slot >= 0 && slot < PLAYER_SLOT_COUNT) {
        if (res_mgr) {
            u16 *mdl_id = &mgr->pb_handles[slot].mdl_id;
            u16 *anim2_id;
            u16 *anim1_id;
            ResMgr_UnregisterModel(res_mgr, *mdl_id);
            *mdl_id = PLAYER_HANDLE_NONE;
            anim2_id = &mgr->pb_handles[slot].anim2_id;
            ResMgr_UnregisterAnim(res_mgr, *anim2_id);
            *anim2_id = PLAYER_HANDLE_NONE;
            anim1_id = &mgr->pb_handles[slot].anim1_id;
            ResMgr_UnregisterAnim(res_mgr, *anim1_id);
            *anim1_id = PLAYER_HANDLE_NONE;
        }
        pb_narc = mgr->pb_narc_slots[slot];
        if (pb_narc) {
            delete pb_narc;
            mgr->pb_narc_slots[slot] = 0;
        }
    }
}
}
