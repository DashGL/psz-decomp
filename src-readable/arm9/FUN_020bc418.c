// FUN_020bc418 - readable. matched: src/arm9/FUN_020bc418.c
/* Start an asynchronous NitroFS load of a NARC archive, invoking
 * NARC_OnAsyncDone once the read completes. */
#include <psz_core.h>

#define File_GetSize   FUN_020ba288
#define File_ReadAsync FUN_020ba0c8
extern int FUN_020ba288(const char *path);
extern void FUN_020ba0c8(const char *path, void *dst, void (*cb)(NARCArchive *), NARCArchive *ctx);

int NARC_LoadAsync(NARCArchive *arc, const char *path, void *user_buf)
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
    File_ReadAsync(path, arc->data_buf, NARC_OnAsyncDone, arc);
    arc->state = NARC_STATE_LOADING;
    return 1;
}
