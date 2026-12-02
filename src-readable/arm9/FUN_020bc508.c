// FUN_020bc508 - readable. matched: src/arm9/FUN_020bc508.c
/* Return the entry pointer at index from a mounted NARCArchive, or NULL if unmounted. */
#include <psz_core.h>

void *NARC_GetFileByIndex(void *archive, u32 index)
{
    NARCArchive *arc = archive;

    if (arc->state != NARC_STATE_MOUNTED)
        return 0;
    return NNS_FndGetArchiveFileByIndex(arc->fs_archive, index);
}
