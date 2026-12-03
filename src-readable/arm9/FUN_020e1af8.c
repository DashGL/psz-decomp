// FUN_020e1af8 - readable. matched: src/arm9/FUN_020e1af8.c
/* Send a DWC transport payload to the target AID with the given flags. */
#include "psz_upper_v1.h"

void DwcTransport_Send(s32 aid, const void *data, s32 size, s32 flags)
{
    DwcTransport_SendPacket(aid, data, size, flags);
}
