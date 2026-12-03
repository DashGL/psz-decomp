// FUN_020e91b4 - readable. matched: src/arm9/FUN_020e91b4.c
/* Store the matchmaking keep-alive callback and port into the matchmaking control block. */
#include "psz_upper_v4.h"

DwcMatchCtrl *DwcMatch_SetKeepAliveConfig(u32 callback, u16 port)
{
    DwcMatchCtrl *ctrl = Upper4_DwcMatch_GetCtrl();
    ctrl->keepalive_cb = callback;
    ctrl = Upper4_DwcMatch_GetCtrl();
    ctrl->keepalive_port = port;
    return ctrl;
}
