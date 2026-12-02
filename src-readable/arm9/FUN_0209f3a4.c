// FUN_0209f3a4 - readable. matched: src/arm9/FUN_0209f3a4.c
/* Load a 16-byte-aligned texture file and register it with ResMgr if present. */
#include <psz_world_fx.h>

void FieldEffectMgr_LoadTexture(const char *file_path, void **out_buf, u16 *out_tex_handle)
{
    u32 file_bytes = 0;

    *out_buf = File_LoadAligned(file_path, &file_bytes, FIELD_EFFECT_FILE_ALIGN);
    if (*out_buf) {
        void *res_mgr = g_ResMgr;

        if (res_mgr)
            *out_tex_handle = ResMgr_RegisterTex(res_mgr, *out_buf);
    }
}
