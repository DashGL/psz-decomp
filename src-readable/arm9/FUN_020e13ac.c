// FUN_020e13ac - readable. matched: src/arm9/FUN_020e13ac.c
/* Register the DWC connection-closed callback and user parameter. */
#include "psz_upper_v4.h"

s32 DwcMain_SetCloseCallback(u32 callback, u32 user_param)
{
    if (!g_DwcMainGlobals.ctrl)
        return 0;
    g_DwcMainGlobals.ctrl->close_cb = callback;
    g_DwcMainGlobals.ctrl->close_param = user_param;
    return 1;
}
