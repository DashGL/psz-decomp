// FUN_020e9968 - readable. matched: src/arm9/FUN_020e9968.c
/* Register the DWC transport send completion callback, returning 1 if initialized. */
#include "psz_upper_v4.h"

s32 DwcTransport_SetSendCallback(u32 callback)
{
    DwcTransportCtrl *ctrl = g_DwcTransportCtrl;
    if (!ctrl)
        return 0;
    ctrl->send_cb = callback;
    return 1;
}
