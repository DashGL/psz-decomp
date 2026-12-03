// FUN_020c98cc - readable. matched: src/arm9/FUN_020c98cc.c
/* Append a GP \authadd\ buddy authorization command to the connection socket output buffer. */
#include "psz_upper_v7.h"

s32 Gpi_SendAuthAdd(GpiConnection **conn_ptr, GpiProfile *profile)
{
    GpiConnection *conn = *conn_ptr;
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiCmdAuthAdd);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeySessKey);
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, conn->sess_key);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeyFromProfileId);
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, profile->profile_id);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeySig);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, profile->auth_sig);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, g_GpiKeyFinal);
    return GP_ERR_OK;
}
