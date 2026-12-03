// FUN_020e1e08 - readable. matched: src/arm9/FUN_020e1e08.c
/* Advance the DWC login state machine, poll GP, and enforce the 60-second timeout. */
#include "psz_upper_v6.h"

void DwcLogin_Process(void)
{
    if (g_DwcLoginGlobals.ctrl == 0)
        return;
    if (Upper6_DwcError_HasError())
        return;
    switch (g_DwcLoginGlobals.ctrl->state) {
    case 1:
        Upper6_DwcLogin_ProcessAuth();
        break;
    case 2:
    case 3:
    case 4:
        if (g_DwcLoginGlobals.ctrl->gp_conn && *g_DwcLoginGlobals.ctrl->gp_conn)
            Upper6_Gp_Process(g_DwcLoginGlobals.ctrl->gp_conn);
        if (g_DwcLoginGlobals.ctrl->gp_connecting) {
            u64 cur_tick = Upper6_OsGetTick();
            if (UPPER6_TICKS_TO_MS_DIV(cur_tick - g_DwcLoginGlobals.ctrl->connect_start_tick) > DWC_LOGIN_TIMEOUT_MS) {
                Upper6_DwcLogin_HandleError(DWC_ERROR_NETWORK, DWC_ECODE_LOGIN_TIMEOUT);
                g_DwcLoginGlobals.ctrl->gp_connecting = 0;
            }
        }
        break;
    case 0:
    case 5:
        break;
    }
}
