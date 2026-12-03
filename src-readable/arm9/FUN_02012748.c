// FUN_02012748 - readable. matched: src/arm9/FUN_02012748.c
/* Unmount an NNS_Fnd archive by unloading its NitroFS archive and releasing its registered name. */
#include "psz_arm_tail_v1.h"

int AT1_NNS_FndUnmountArchive(At1FsArchive *arc)
{
    if (!FS_UnloadArchive(arc))
        return 0;
    FS_ReleaseArchiveName(arc);
    return 1;
}
