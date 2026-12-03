// FUN_020e07a8 - readable. matched: src/arm9/FUN_020e07a8.c
/* Transition inet control to error-check state and return whether a fatal flag is set. */
#include "psz_upper_v6.h"

s32 DwcInet_CheckApError(void)
{
    DwcInetWork *inet_ctrl = g_DwcInetGlobalsAlt.ctrl;
    if (inet_ctrl == 0)
        return 0;
    if (inet_ctrl->ap_status) {
        inet_ctrl->state = DWC_INET_STATE_ERROR_CHECK;
        Upper6_DwcInet_GetState();
        if (g_DwcInetGlobalsAlt.ctrl->fatal_flag)
            return 1;
        return 0;
    }
    return 0;
}
