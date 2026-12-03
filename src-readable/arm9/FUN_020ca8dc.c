// FUN_020ca8dc - readable. matched: src/arm9/FUN_020ca8dc.c
/* Copy a bounded buddy message string and append a \bm\ command to the GP output buffer. */
#include "psz_upper_v7.h"

s32 Gpi_SendBuddyMsgRaw(GpiConnection **conn_ptr, s32 target_profile_id, s32 msg_type, const void *msg_text)
{
    char msg_copy[0xdb0];
    GpiConnection *conn = *conn_ptr;

    Gpi_StrNCopyZ(msg_copy, msg_text, GP_BM_MAX_BUF_LEN);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiCmdBm);
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, msg_type);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeySessKey);
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, conn->sess_key);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeyTarget);
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, target_profile_id);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeyMsg);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, msg_copy);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeyFinal);
    return GP_ERR_OK;
}
