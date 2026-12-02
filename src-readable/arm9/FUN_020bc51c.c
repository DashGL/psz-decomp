// FUN_020bc51c - readable. matched: src/arm9/FUN_020bc51c.c
/* Look up an entry pointer by name inside a mounted NARCArchive ("<mount>:/<name>"). */
#include <psz_core.h>

#define kNarcEntryPathFmt D_020fc978
extern const char D_020fc978[];

void *NARC_GetFileByName(NARCArchive *arc, const char *entry_name)
{
    char full_path[64];

    if (arc->state != NARC_STATE_MOUNTED)
        return 0;
    crt_snprintf(full_path, sizeof(full_path), kNarcEntryPathFmt, arc->mount_name, entry_name);
    return NNS_FndGetArchiveFileByName(full_path);
}
