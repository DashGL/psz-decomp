// FUN_020bc3c0 - readable. matched: src/arm9/FUN_020bc3c0.c
/* Synchronously load a NARC archive file from NitroFS into user_buf (or an
 * allocated 32-byte-aligned buffer) and mount it via NNS_FndMountArchive. */
#include <psz_core.h>

#define File_GetSize  FUN_020ba288
#define File_ReadSync FUN_020ba2d4
extern int FUN_020ba288(const char *path);
extern void FUN_020ba2d4(const char *path, void *dst);

u32 NARC_LoadSync(NARCArchive *arc, const char *path, void *user_buf)
{
    int size;

    if (arc->state == NARC_STATE_MOUNTED)
        return 0;
    size = File_GetSize(path);
    if (size <= 0)
        return 0;
    if (user_buf) {
        arc->owns_buf = 0;
        arc->data_buf = user_buf;
    } else {
        NARC_AllocBuffer(arc, size, 32);
        if (!arc->data_buf)
            return 0;
    }
    File_ReadSync(path, arc->data_buf);
    return NARC_Mount(arc, arc->data_buf);
}
