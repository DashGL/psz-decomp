// FUN_020e068c - readable. matched: src/arm9/FUN_020e068c.c
/* Initialize the DWC internet singleton work area and configure SSL priority. */
#include "psz_upper_v6.h"

void DwcInet_Init(DwcInetWork *inet_ctrl, u32 connect_kind, u32 unused_flag, u32 ssl_priority)
{
    if (!g_DwcInetGlobals.ctrl) {
        MI_CpuFill8(inet_ctrl, 0, DWC_INET_WORK_SIZE);
        inet_ctrl->connect_kind = UPPER6_TO_U16(connect_kind);
        inet_ctrl->init_flag = 1;
        inet_ctrl->state = DWC_INET_STATE_INIT;
        inet_ctrl->substate = 0;
        inet_ctrl->fatal_flag = 0;
        inet_ctrl->auth_state = 0;
        g_DwcInetGlobals.ctrl = inet_ctrl;
        Upper6_Ssl_SetPriority(ssl_priority);
    }
}
