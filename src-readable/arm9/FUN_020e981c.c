// FUN_020e981c - readable. matched: src/arm9/FUN_020e981c.c
/* Send a reliable raw payload to a peer AID via the DWC transport layer. */
#include "psz_upper_v4.h"

s32 DwcTransport_SendReliableRaw(void *data, s32 size, s32 aid)
{
    return Upper4_DwcTransport_SendRaw(1, data, size, aid);
}
