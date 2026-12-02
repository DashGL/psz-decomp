// FUN_0203f108 - readable. matched: src/arm9/FUN_0203f108.c
// Extracts and registers the Photon Blast model and two animation files for a player slot.

#include <psz_player.h>

extern void *g_ResMgr;

void PlayerManager_MountPhotonBlast(PlayerManager *mgr, int slot) {
    void *res_mgr = g_ResMgr;
    if (res_mgr && slot >= 0 && slot < PLAYER_SLOT_COUNT) {
        u16 handle;
        mgr->pb_bufs[slot].mdl_buf = NARC_GetFileByIndex(mgr->pb_narc_slots[slot], 0);
        if (mgr->pb_bufs[slot].mdl_buf)
            mgr->pb_handles[slot].mdl_id = ResMgr_RegisterModel(res_mgr, mgr->pb_bufs[slot].mdl_buf, 0);
        mgr->pb_bufs[slot].anim2_buf = NARC_GetFileByIndex(mgr->pb_narc_slots[slot], 2);
        handle = ResMgr_RegisterAnim(res_mgr, mgr->pb_bufs[slot].anim2_buf, 0, 0);
        mgr->pb_handles[slot].anim2_id = handle;
        mgr->pb_bufs[slot].anim1_buf = NARC_GetFileByIndex(mgr->pb_narc_slots[slot], 1);
        handle = ResMgr_RegisterAnim(res_mgr, mgr->pb_bufs[slot].anim1_buf, 0, 0);
        mgr->pb_handles[slot].anim1_id = handle;
    }
}
