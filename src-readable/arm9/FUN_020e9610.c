// FUN_020e9610 - readable. matched: src/arm9/FUN_020e9610.c
/* Store the global DWC transport control flag word. */
#include "psz_upper_v1.h"

void DwcTransport_SetFlag(s32 flag_value)
{
    g_DwcTransportState[1] = flag_value;
}
