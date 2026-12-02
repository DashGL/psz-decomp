// FUN_020c21a8 - readable. matched: src/arm9/FUN_020c21a8.c
/* Synchronously load a 2D archive and unpack its character and optional palette data. */
#include <psz_engine_v4.h>

void *G2dRes_LoadCharAndPlttSync(
    void *unused_mgr, void **out_char, void **out_pltt, const void *path)
{
    u32 loaded_size = 0;
    void *file_buf = File_LoadSync(path, &loaded_size, G2D_RES_LOAD_ALIGN);

    if (file_buf && !NNS_G2dGetUnpackedBGCharData(file_buf, out_char)) {
        if (file_buf)
            psz_delete_array(file_buf);
        return 0;
    }
    if (!NNS_G2dGetUnpackedPaletteData(file_buf, out_pltt))
        *out_pltt = 0;
    return file_buf;
}
