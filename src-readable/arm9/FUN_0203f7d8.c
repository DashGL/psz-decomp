// FUN_0203f7d8 - readable. matched: src/arm9/FUN_0203f7d8.c
// Polls pending player animation and Photon Blast NARC loads each frame and mounts completed slots.

#include <psz_player.h>

void PlayerManager_Update(PlayerManager *mgr) {
    int slot;
    int all_done;
    NARCArchive *arc;
    if (mgr->anim_loading_flag == 1) {
        all_done = 1;
        for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++) {
            arc = mgr->anim_narc_slots[slot];
            if (arc) {
                if (arc->state == NARC_STATE_MOUNTED) {
                    if (!mgr->slot_anim_loaded[slot]) {
                        PlayerManager_MountAnimAssets(mgr, slot);
                        mgr->slot_anim_loaded[slot] = 1;
                    }
                } else if (arc->state == NARC_STATE_LOADING)
                    all_done = 0;
            }
        }
        for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++) {
            arc = mgr->pb_narc_slots[slot];
            if (arc) {
                if (arc->state == NARC_STATE_MOUNTED) {
                    if (!mgr->slot_pb_loaded[slot]) {
                        PlayerManager_MountPhotonBlast(mgr, slot);
                        mgr->slot_pb_loaded[slot] = 1;
                    }
                } else if (arc->state == NARC_STATE_LOADING)
                    all_done = 0;
            }
        }
        if (all_done == 1)
            mgr->anim_loading_flag = 0;
    }
    mgr->frame_counter++;
    PartySync_UpdatePlayerList();
}
