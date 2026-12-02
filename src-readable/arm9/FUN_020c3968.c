// FUN_020c3968 - readable. matched: src/arm9/FUN_020c3968.c
/* Load a font file into a 32-byte aligned buffer and initialize the font resource. */
#include <psz_engine_v3.h>

s32 FontMgr_LoadFile(FontManager *mgr, const void *path)
{
    u32 file_size;

    if (FontMgr_IsLoaded(mgr) == 1)
        return 1;
    file_size = File_GetSize(path);
    if (file_size != SAVE_SIZE_INVALID) {
        mgr->font_buf = 0;
        mgr->font_buf = psz_alloc_aligned_ex(file_size, FONT_FILE_ALIGN);
        if (File_ReadIntoBuffer(path, mgr->font_buf) != SAVE_SIZE_INVALID) {
            Font_InitResource(&mgr->font_handle, mgr->font_buf);
            return 1;
        }
    }
    return 0;
}
