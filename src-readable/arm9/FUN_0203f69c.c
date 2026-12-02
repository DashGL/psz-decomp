// FUN_0203f69c - readable. matched: src/arm9/FUN_0203f69c.c
// Destroys all PlayerManager resources and frees the PlayerManager object itself.

#include <psz_player.h>

extern "C" {
extern void *g_PlayerManagerVtable[];
extern void *g_ResMgr;

PlayerManager *PlayerManager_Delete(PlayerManager *mgr) {
    int slot;
    void *res_mgr;
    mgr->vtable = g_PlayerManagerVtable;
    res_mgr = g_ResMgr;
    if (res_mgr) {
        for (slot = 0; slot < PLAYER_ALWAYS_ANIM_COUNT; slot++) {
            if (mgr->always_anim_handles[slot] != PLAYER_HANDLE_NONE) {
                ResMgr_UnregisterAnim(res_mgr, mgr->always_anim_handles[slot]);
                mgr->always_anim_handles[slot] = PLAYER_HANDLE_NONE;
            }
        }
    }
    if (mgr->always_narc) {
        delete mgr->always_narc;
        mgr->always_narc = 0;
    }
    if (mgr->pb_param_raw) {
        psz_delete_array(mgr->pb_param_raw);
        mgr->pb_param_raw = 0;
    }
    if (mgr->player_model_zarc) {
        delete mgr->player_model_zarc;
        mgr->player_model_zarc = 0;
    }
    PlayerManager_UnregisterAllSlots(mgr);
    for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++)
        PlayerManager_UnloadAnimSlot(mgr, slot);
    for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++) {
        if (mgr->slot_bufs[slot].tex_buf) {
            psz_delete_array(mgr->slot_bufs[slot].tex_buf);
            mgr->slot_bufs[slot].tex_buf = 0;
        }
    }
    for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++) {
        if (mgr->slot_bufs[slot].mdl_buf) {
            if (mgr->mdl_heap_flag[slot] == 1)
                WifiHeap_Free(PLAYER_WIFI_HEAP_ID, mgr->slot_bufs[slot].mdl_buf, PLAYER_MDL_DEFAULT_CAP);
            else
                psz_delete_array(mgr->slot_bufs[slot].mdl_buf);
            mgr->slot_bufs[slot].mdl_buf = 0;
        }
    }
    for (slot = 0; slot < PLAYER_SLOT_COUNT; slot++) {
        if (mgr->tex_zarc_slots[slot]) {
            delete mgr->tex_zarc_slots[slot];
            mgr->tex_zarc_slots[slot] = 0;
        }
    }
    Task_Dtor(mgr);
    psz_free_obj(mgr);
    return mgr;
}
}
