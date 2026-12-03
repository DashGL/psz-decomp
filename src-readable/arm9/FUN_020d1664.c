// FUN_020d1664 - readable. matched: src/arm9/FUN_020d1664.c
/* Format and send a GP transfer reply command with result code and optional message. */
#include "psz_upper_v8.h"

s32 Gpi_SendTransferReply(void *conn, void *peer, void *buf, void *result_code, const char *message)
{
    char reply_buf[GPI_XFER_REPLY_BUF_SIZE];
    s32 status;
    if (!message)
        message = g_GpiEmptyStr;
    status = Gpi_SendTransferHeader(conn, buf, GPI_XFER_REPLY_CMD, peer);
    if (status)
        return status;
    Upper8_OsSPrintf(reply_buf, g_GpiXferReplyFmt, GPI_XFER_PROTO_VERSION, result_code);
    status = Gpi_AppendStringToBuffer(conn, buf, reply_buf);
    if (status)
        return status;
    status = Gpi_SendTransferFooter(conn, buf, message, -1);
    if (status)
        return status;
    return 0;
}
