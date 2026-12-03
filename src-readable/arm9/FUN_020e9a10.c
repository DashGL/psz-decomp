// FUN_020e9a10 - readable. matched: src/arm9/FUN_020e9a10.c
/* Dispatch a DWC transport packet to either the reliable or unreliable send path. */
#include "psz_upper_v4.h"

void DwcTransport_SendPacket(s32 aid, const void *data, s32 size, s32 reliable)
{
    if (g_DwcTransportCtrlAlt && data && size) {
        if (reliable)
            Upper4_DwcTransport_SendRel(aid, data, size, reliable);
        else
            Upper4_DwcTransport_SendUnrel(aid, data, size, reliable);
    }
}
