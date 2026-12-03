// FUN_020cde40 - readable. matched: src/arm9/FUN_020cde40.c
/* Append a \getprofile\ request command to the GP connection socket output buffer. */
#include "psz_upper_v7.h"

s32 Gpi_SendGetProfile(GpiConnection **conn_ptr, s32 target_profile_id, s32 op_id)
{
    GpiConnection *conn = *conn_ptr;
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiCmdGetProfile);
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, conn->sess_key);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeyProfileId);
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, target_profile_id);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeyOpId);
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, op_id);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeyFinalInfo);
    return GP_ERR_OK;
}
