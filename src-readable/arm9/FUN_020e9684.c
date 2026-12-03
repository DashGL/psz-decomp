// FUN_020e9684 - readable. matched: src/arm9/FUN_020e9684.c
/* Return nonzero if queued DWC transport bytes remain below the 24 KiB send quota. */
#include "psz_upper_v4.h"

s32 DwcTransport_CanSendMore(void)
{
    return g_DwcTransportStats.queued_bytes < DWC_TRANSPORT_SEND_QUOTA_BYTES;
}
