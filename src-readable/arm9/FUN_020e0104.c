// FUN_020e0104 - readable. matched: src/arm9/FUN_020e0104.c
/* Store the DWC NetCheck result word while holding the work mutex. */
#include "psz_upper_v4.h"

void DwcNetcheck_SetResultLocked(u32 result)
{
    Upper4_OsLockMutex(g_DwcNetcheckWork->mutex);
    g_DwcNetcheckWork->result = result;
    Upper4_OsUnlockMutex(g_DwcNetcheckWork->mutex);
}
