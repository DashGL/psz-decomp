// FUN_020e961c - readable. matched: src/arm9/FUN_020e961c.c
/* Return the global DWC transport control flag word. */
#include "psz_upper_v1.h"

s32 DwcTransport_GetFlag(void)
{
    return g_DwcTransportState[1];
}
