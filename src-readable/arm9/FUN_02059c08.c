// FUN_02059c08 - readable. matched: src/arm9/FUN_02059c08.c
/* Install a custom archive procedure and flag mask, clearing both if either is zero. */
#include "psz_nitro_arm_v3.h"

void FS_SetArchiveProc(FSArchive *arc, u32 proc_func, u32 proc_flags)
{
    if (!proc_flags)
        proc_func = 0;
    else if (!proc_func)
        proc_flags = 0;
    arc->proc_func = proc_func;
    arc->proc_flag = proc_flags;
}
