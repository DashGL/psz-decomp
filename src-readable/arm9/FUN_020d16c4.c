// FUN_020d16c4 - readable. matched: src/arm9/FUN_020d16c4.c
/* Parse a GP transfer message payload and forward the three transfer fields. */
#include "psz_upper_v5.h"

void Gpi_HandleXferMessage(void *conn, s32 profile, s32 unused_arg, const char *input)
{
    char xfer_buf[GPI_XFER_BUF_SIZE];
    s32 xfer_fields[GPI_XFER_FIELD_COUNT];
    if (Gpi_ValueForKey(input, g_GpiXferKeyStr, xfer_buf, GPI_XFER_BUF_SIZE)) {
        if (Upper5_Sscanf3(xfer_buf, g_GpiXferScanFmt, &xfer_fields[0], &xfer_fields[1], &xfer_fields[2]) == GPI_XFER_FIELD_COUNT)
            Gpi_HandleTransferOp(conn, xfer_fields, profile, GPI_XFER_MSG_KIND, 0);
    }
}
