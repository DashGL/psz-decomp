// FUN_020bc548 - readable. matched: src/arm9/FUN_020bc548.c
/* Return the byte size of an entry by name inside a mounted NARCArchive, or -1. */
#include <psz_core.h>

#define File_GetSize      FUN_020ba288
#define kNarcEntryPathFmt D_020fc980
extern int FUN_020ba288(const char *path);
extern const char D_020fc980[];

int NARC_GetFileSizeByName(NARCArchive *arc, const char *entry_name)
{
    char full_path[64];

    if (arc->state != NARC_STATE_MOUNTED)
        return -1;
    crt_snprintf(full_path, sizeof(full_path), kNarcEntryPathFmt, arc->mount_name, entry_name);
    return File_GetSize(full_path);
}
