// FUN_0203e9fc - readable. matched: src/arm9/FUN_0203e9fc.c
// Unregisters all animation, texture, and model handles across all 4 player slots.

#include <psz_player.h>

extern void *g_ResMgr;

void PlayerManager_UnregisterAllSlots(PlayerManager *mgr) {
    void *res_mgr = g_ResMgr;
    int slot;
    int anim;
    if (res_mgr) {
        for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++) {
            for (anim = 0; anim < PLAYER_ANIM_COUNT; anim++) {
                ResMgr_UnregisterAnim(res_mgr, mgr->slot_handles[slot].anim_ids[anim]);
                mgr->slot_handles[slot].anim_ids[anim] = PLAYER_HANDLE_NONE;
            }
        }
        for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++) {
            ResMgr_UnregisterTex(res_mgr, mgr->slot_handles[slot].tex_id);
            mgr->slot_handles[slot].tex_id = PLAYER_HANDLE_NONE;
        }
        for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++) {
            ResMgr_UnregisterModel(res_mgr, mgr->slot_handles[slot].mdl_id);
            mgr->slot_handles[slot].mdl_id = PLAYER_HANDLE_NONE;
        }
    }
}
