// FUN_020de2d0 - readable. matched: src/arm9/FUN_020de2d0.c
/* Store the DWC authentication result code under the auth work block's mutex. */
#include "psz_upper_v3.h"

void DwcAuth_SetResultLocked(s32 result_code)
{
    Upper_OsLockMutex(g_DwcAuthWorkTable[2]->mutex);
    g_DwcAuthWorkTable[2]->result_code = result_code;
    Upper_OsUnlockMutex(g_DwcAuthWorkTable[2]->mutex);
}
