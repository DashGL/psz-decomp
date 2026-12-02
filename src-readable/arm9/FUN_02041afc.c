// FUN_02041afc - readable. matched: src/arm9/FUN_02041afc.c
// Loads an .nsbtx texture file into 16B-aligned memory and registers it with the 3D resource manager.

#include <psz_scene.h>

extern void *g_ResMgr;

void SceneLand_LoadTexture(const char *tex_path, void **out_buf, u16 *out_handle) {
    void *res_mgr = g_ResMgr;
    if (res_mgr) {
        u32 size = 0;
        *out_buf = File_LoadAligned(tex_path, &size, SCENE_FILE_ALIGN);
        *out_handle = ResMgr_RegisterTex(res_mgr, *out_buf);
    }
}
