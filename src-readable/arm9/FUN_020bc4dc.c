// FUN_020bc4dc - readable. matched: src/arm9/FUN_020bc4dc.c
/* Mount a raw NARC binary via NNS_FndMountArchive and latch state = NARC_STATE_MOUNTED. */
#include <psz_core.h>

u32 NARC_Mount(NARCArchive *arc, void *binary)
{
    if (arc->state == NARC_STATE_MOUNTED)
        return 0;
    if (!NNS_FndMountArchive(arc->fs_archive, arc->mount_name, binary))
        return 0;
    arc->state = NARC_STATE_MOUNTED;
    return 1;
}
