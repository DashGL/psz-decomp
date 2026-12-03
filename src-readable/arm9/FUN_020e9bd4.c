// FUN_020e9bd4 - readable. matched: src/arm9/FUN_020e9bd4.c
/* Return a pointer to the 48-byte DWC transport connection slot for the given AID. */
#include "psz_upper_v4.h"

DwcTransportConn *DwcTransport_GetConnSlot(u32 aid)
{
    return &g_DwcTransportCtrl->connections[aid];
}
