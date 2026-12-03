// FUN_020e2454 - readable. matched: src/arm9/FUN_020e2454.c
/* Return 1 if the DWC login control block is in the logged-in state. */
#include "psz_upper_v4.h"

s32 DwcLogin_IsLoggedIn(void)
{
    DwcLoginWork *work = g_DwcLoginGlobals.ctrl;
    if (work && work->state == DWC_LOGIN_STATE_LOGGED_IN)
        return 1;
    return 0;
}
