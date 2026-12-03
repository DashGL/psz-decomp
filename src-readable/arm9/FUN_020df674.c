// FUN_020df674 - readable. matched: src/arm9/FUN_020df674.c
/* Read and return the DWC net-check state word while holding its mutex. */
#include "psz_upper_v3.h"

s32 DwcNetcheck_GetStateLocked(void)
{
    s32 cur_state;
    DwcNetcheckWork *work;
    Upper_OsLockMutex(g_DwcNetcheckWorkPtr->mutex);
    work = g_DwcNetcheckWorkPtr;
    cur_state = work->state;
    Upper_OsUnlockMutex(work->mutex);
    return cur_state;
}
