// FUN_0203e9b0 - readable. matched: src/arm9/FUN_0203e9b0.c
// Unregisters the texture and model handles for a single player slot (0..3).

#include <psz_player.h>

extern void *g_ResMgr;

void PlayerManager_UnregisterModelTex(PlayerManager *mgr, int slot) {
    void *res_mgr = g_ResMgr;
    if (res_mgr && slot >= 0 && slot < PLAYER_SLOT_COUNT) {
        ResMgr_UnregisterTex(res_mgr, mgr->slot_handles[slot].tex_id);
        mgr->slot_handles[slot].tex_id = PLAYER_HANDLE_NONE;
        ResMgr_UnregisterModel(res_mgr, mgr->slot_handles[slot].mdl_id);
        mgr->slot_handles[slot].mdl_id = PLAYER_HANDLE_NONE;
    }
}
