// FUN_0203e72c - readable. matched: src/arm9/FUN_0203e72c.c
// Loads a player character model from player_model.zarc and its matching texture from player/<id>_tex.zarc.

#pragma block_assign on
#pragma always_inline on

#include <psz_player.h>

extern "C" {
extern char g_PlayerTexSuffix[];
extern char *g_PlayerModelNames[];
extern char g_PlayerPathScratch[];
extern char g_PlayerTexPathFmt[];

int PlayerManager_LoadCharacterModel(PlayerManager *mgr, PlayerAppearance *app, int slot) {
    if (mgr->tex_zarc_slots[slot]) {
        delete mgr->tex_zarc_slots[slot];
        mgr->tex_zarc_slots[slot] = 0;
    }
    if (mgr->player_model_zarc && slot >= 0 && slot < PLAYER_SLOT_COUNT) {
        int mdl_idx = PlayerAppearance_GetModelIndex(app);
        int tex_idx = PlayerAppearance_GetTexIndex(app);
        mgr->appearances[slot] = *app;

        mgr->slot_bufs[slot].mdl_size = ZARC_GetEntrySize(mgr->player_model_zarc, mdl_idx);
        if (mgr->slot_bufs[slot].mdl_size > PLAYER_MDL_DEFAULT_CAP) {
            if (mgr->wifi_mode == 1)
                WifiHeap_Free(PLAYER_WIFI_HEAP_ID, mgr->slot_bufs[slot].mdl_buf, PLAYER_MDL_DEFAULT_CAP);
            else
                psz_delete_array(mgr->slot_bufs[slot].mdl_buf);
            mgr->slot_bufs[slot].mdl_buf = 0;
            mgr->slot_bufs[slot].mdl_buf = psz_alloc_array_aligned(mgr->slot_bufs[slot].mdl_size, PLAYER_BUF_ALIGN);
        }
        PlayerZarc_ReadSync(mgr->player_model_zarc, mdl_idx, mgr->slot_bufs[slot].mdl_buf);

        PlayerZarcSlot *tex_zarc = PlayerZarc_Alloc();
        if (tex_zarc) {
            PSZ_SNPrintf(g_PlayerPathScratch, PLAYER_PATH_BUF_SIZE, g_PlayerTexPathFmt, g_PlayerModelNames[mdl_idx], g_PlayerTexSuffix);
            tex_zarc = PlayerZarc_Open(tex_zarc, g_PlayerPathScratch);
        }
        mgr->tex_zarc_slots[slot] = tex_zarc;
        if (mgr->tex_zarc_slots[slot]) {
            mgr->slot_bufs[slot].tex_size = ZARC_GetEntrySize(mgr->tex_zarc_slots[slot], tex_idx);
            if (mgr->slot_bufs[slot].tex_size > PLAYER_TEX_DEFAULT_CAP) {
                if (mgr->wifi_mode == 1)
                    psz_delete_array(mgr->slot_bufs[slot].tex_buf);
                else
                    psz_delete_array(mgr->slot_bufs[slot].tex_buf);
                mgr->slot_bufs[slot].tex_buf = 0;
                mgr->slot_bufs[slot].tex_buf = psz_alloc_array_aligned(mgr->slot_bufs[slot].tex_size, PLAYER_BUF_ALIGN);
            }
            PlayerZarc_ReadSync(mgr->tex_zarc_slots[slot], tex_idx, mgr->slot_bufs[slot].tex_buf);
        }
        PlayerManager_RegisterModelTex(mgr, slot);
        if (mgr->tex_zarc_slots[slot]) {
            delete mgr->tex_zarc_slots[slot];
            mgr->tex_zarc_slots[slot] = 0;
        }
        return slot;
    }
    return PLAYER_SLOT_INVALID;
}
}
