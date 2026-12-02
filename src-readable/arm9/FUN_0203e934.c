// FUN_0203e934 - readable. matched: src/arm9/FUN_0203e934.c
// Registers the loaded texture and model buffers for a player slot with the 3D resource manager.

#include <psz_player.h>

extern void *g_ResMgr;

void PlayerManager_RegisterModelTex(PlayerManager *mgr, int slot) {
    void *res_mgr = g_ResMgr;
    if (res_mgr) {
        void *buf = mgr->slot_bufs[slot].tex_buf;
        if (buf) {
            u16 *tex_handle = &mgr->slot_handles[slot].tex_id;
            if (*tex_handle == PLAYER_HANDLE_NONE) {
                *tex_handle = ResMgr_RegisterTex(res_mgr, buf);
            }
        }
        buf = mgr->slot_bufs[slot].mdl_buf;
        if (buf) {
            u16 *mdl_handle = &mgr->slot_handles[slot].mdl_id;
            if (*mdl_handle == PLAYER_HANDLE_NONE) {
                *mdl_handle = ResMgr_RegisterModel(res_mgr, buf, 0);
            }
        }
    }
}
