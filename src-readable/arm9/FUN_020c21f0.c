// FUN_020c21f0 - readable. matched: src/arm9/FUN_020c21f0.c
/* Synchronously load a 2D cell bank file and unpack it, freeing the buffer on failure. */
#include <psz_engine_v4.h>

void *G2dRes_LoadCellSync(void *unused_mgr, u32 out_bank, const void *path)
{
    u32 loaded_size = 0;
    void *file_buf = File_LoadSync(path, &loaded_size, G2D_RES_LOAD_ALIGN);

    if (file_buf) {
        if (NNS_G2dGetUnpackedCellBank(file_buf, out_bank))
            return file_buf;
        if (file_buf)
            psz_delete_array(file_buf);
        return 0;
    }
    return 0;
}
