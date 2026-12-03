// FUN_020ddbb0 - readable. matched: src/arm9/FUN_020ddbb0.c
/* Read the active DWC Auth state word under its mutex, or return 22 if uninitialized. */
#include "psz_upper_v5.h"

u32 DwcAuth_GetStateLocked(void)
{
    DwcAuthWork *auth_work = UPPER5_AUTH_RELOAD_CTX();
    u32 auth_state;
    if (!auth_work)
        return DWC_AUTH_STATE_UNINIT;
    Upper5_OsLockMutex(auth_work->mutex);
    auth_work = UPPER5_AUTH_RELOAD_CTX();
    auth_state = auth_work->state;
    Upper5_OsUnlockMutex(auth_work->mutex);
    return auth_state;
}
