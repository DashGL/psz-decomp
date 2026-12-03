// FUN_020e9be4 - readable. matched: src/arm9/FUN_020e9be4.c
/* Return the current send state byte for the given DWC transport AID slot. */
#include "psz_upper_v4.h"

u32 DwcTransport_GetSendState(u32 aid)
{
    return g_DwcTransportCtrl->connections[aid].send_state;
}
