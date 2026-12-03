// FUN_020cf334 - readable. matched: src/arm9/FUN_020cf334.c
/* Format a GPI transfer message header string and append it with escaping to buffer. */
#include "psz_upper_v2.h"

s32 Gpi_AppendTransferHeader(void *conn_ptr, void *buffer, s32 msg_type, GpiTransferId *xfer_id)
{
    char header_buf[GP_KEY_PAIR_BUF_SIZE];
    s32 id_b = xfer_id->id_b;
    s32 id_a = xfer_id->id_a;
    s32 id_c = xfer_id->id_c;
    if (!xfer_id)
        return GP_ERR_NETWORK;
    Upper2_SPrintf(header_buf, g_GpiFmtTransferHeader, msg_type, id_a, id_b, id_c);
    return Gpi_AppendEscapedString(conn_ptr, buffer, header_buf);
}
