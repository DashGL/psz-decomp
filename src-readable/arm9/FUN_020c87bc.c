// FUN_020c87bc - readable. matched: src/arm9/FUN_020c87bc.c
/* Return 1 when GameSpy Core is uninitialized or has no pending tasks, otherwise 0. */
#include "psz_upper_v2.h"

u32 GsCore_IsTaskArrayEmpty(void)
{
    GsCoreState *core = GsCore_GetContext();
    if (!core->initialized)
        return 1;
    if (!GsArray_GetLength(core->task_array))
        return 1;
    return 0;
}
