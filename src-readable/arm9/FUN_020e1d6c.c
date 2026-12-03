// FUN_020e1d6c - readable. matched: src/arm9/FUN_020e1d6c.c
/* Register a DWC transport callback for the specified AID. */
#include "psz_upper_v1.h"

void DwcTransport_RegisterCallback(s32 aid, s32 callback)
{
    DwcTransport_SetCallback(aid, callback);
}
