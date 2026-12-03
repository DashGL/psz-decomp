// FUN_020e9bf8 - readable. matched: src/arm9/FUN_020e9bf8.c
/* Return the current receive state byte for the given DWC transport AID slot. */
#include "psz_upper_v4.h"

u32 DwcTransport_GetRecvState(u32 aid)
{
    return g_DwcTransportCtrl->connections[aid].recv_state;
}
