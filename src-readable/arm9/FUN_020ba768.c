// FUN_020ba768 - readable. matched: src/arm9/FUN_020ba768.c
/* If the object holds an active handle, wait if requested and kick teardown. */
#include "psz_upper_v2.h"

void UpperTeardown_Kick(UpperTeardownObj *obj)
{
    s32 handle = obj->handle;
    if (handle) {
        s32 wait_ticks = Upper2_GetTeardownWait();
        if (wait_ticks)
            Upper2_OsSleep(wait_ticks);
        Upper2_FinishTeardown(handle);
    }
}
