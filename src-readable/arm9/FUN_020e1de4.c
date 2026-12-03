// FUN_020e1de4 - readable. matched: src/arm9/FUN_020e1de4.c
/* Start NAS authentication by registering the auth request hook and setting login state. */
#include "psz_upper_v4.h"

void DwcLogin_StartNasAuth(void)
{
    Upper4_DwcLogin_SetAuthHook(DwcLogin_StartAuthRequest, 0);
    g_DwcLoginGlobalsAlt.ctrl->state = DWC_LOGIN_STATE_AUTH;
    g_DwcLoginGlobalsAlt.ctrl->step = 0;
}
