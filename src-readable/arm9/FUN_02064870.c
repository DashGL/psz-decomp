// FUN_02064870 - readable. matched: src/arm9/FUN_02064870.c
/* Return TRUE if the given Multiboot task descriptor is currently queued or running. */
#include "psz_nitro_arm_v3.h"

s32 MBi_IsTaskBusy(const MBTaskInfo *task)
{
    return task->busy != 0;
}
