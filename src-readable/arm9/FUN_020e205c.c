// FUN_020e205c - readable. matched: src/arm9/FUN_020e205c.c
/* Store NAS credentials, arm the connect timeout timer, and begin GP connection. */
#include "psz_upper_v6.h"

void DwcLogin_StartGpConnect(const char *unique_nick, const char *password, s32 connect_cb, s32 next_state)
{
    Upper6_StrCpy(g_DwcLoginGlobals.ctrl->unique_nick, unique_nick);
    Upper6_StrCpy(g_DwcLoginGlobals.ctrl->password, password);
    {
        DwcLoginWork *login_ctrl = g_DwcLoginGlobals.ctrl;
        login_ctrl->connect_start_tick = Upper6_OsGetTick();
        login_ctrl->gp_connecting = 1;
    }
    if (DwcLogin_HandleGpResult(
            Upper6_Gp_Connect(
                g_DwcLoginGlobals.ctrl->gp_conn,
                g_DwcLoginGlobals.ctrl->unique_nick,
                g_DwcLoginGlobals.ctrl->password,
                1,
                0,
                connect_cb,
                0)) == 0)
        g_DwcLoginGlobals.ctrl->state = next_state;
}
