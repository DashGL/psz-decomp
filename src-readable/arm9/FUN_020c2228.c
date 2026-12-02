// FUN_020c2228 - readable. matched: src/arm9/FUN_020c2228.c
/* Synchronously load a 2D screen file and unpack its screen data and optional palette. */
#include <psz_engine_v4.h>

void *G2dRes_LoadScreenAndPlttSync(
    void *unused_mgr, void **out_scr, void **out_pltt, const void *path)
{
    u32 loaded_size = 0;
    void *file_buf = File_LoadSync(path, &loaded_size, G2D_RES_LOAD_ALIGN);

    if (file_buf && !NNS_G2dGetUnpackedScreenData(file_buf, out_scr)) {
        if (file_buf)
            psz_delete_array(file_buf);
        return 0;
    }
    if (!NNS_G2dGetUnpackedPlttCompress(file_buf, out_pltt))
        *out_pltt = 0;
    return file_buf;
}
