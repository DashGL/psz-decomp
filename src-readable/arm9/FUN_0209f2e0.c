// FUN_0209f2e0 - readable. matched: src/arm9/FUN_0209f2e0.c
/* Mount a model slot's NARC archive, load its texture, register model and animation handles, and bind them. */
#include "psz_game_v8.h"

void NarcModelSlot_LoadAssets(G8NarcModelSlot *slot)
{
    char path_buf[G8_NARC_PATH_BUF_SIZE];
    if (slot->base_name[0]) {
        NARCArchive *arc = psz_new(G8_NARC_OBJ_SIZE);
        if (arc)
            arc = NARC_Ctor(arc, g_G8NarcMountPrefix, 0);
        slot->archive = arc;
        crt_snprintf(path_buf, sizeof(path_buf), g_G8NarcPathFmt, slot);
        if (slot->archive)
            NARC_LoadSync(slot->archive, path_buf, 0);
        crt_snprintf(path_buf, sizeof(path_buf), g_G8TexPathFmt, slot);
        G8ModelSlot_LoadTex(path_buf, &slot->extra_handle, &slot->tex_handle);
        if (slot->archive) {
            G8RenderSceneMgr *scene = g_G8RenderSceneMgr;
            if (scene) {
                void *entry_data = NARC_GetFileByName(slot->archive, g_G8ModelEntryName);
                slot->model_handle = G8Scene_RegisterModel(scene, entry_data, 0);
                entry_data = NARC_GetFileByName(slot->archive, g_G8AnimEntryName);
                slot->anim_handle = G8Scene_RegisterAnim(scene, entry_data, 4, 0);
                G8Scene_BindModelTex(scene, slot->model_handle, slot->tex_handle);
            }
        }
    }
}
