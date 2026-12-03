// FUN_020cc950 - readable. matched: src/arm9/FUN_020cc950.c
/* Poll the GP server TCP socket during connect and advance connection state on success or refusal. */
#include "psz_upper_v7.h"

s32 Gpi_CheckConnect(GpiConnection **conn_ptr)
{
    s32 sock_state;
    GpiConnection *conn = *conn_ptr;
    s32 poll_err = Gpi_CheckSocketConnect(conn_ptr, conn->cm_socket, &sock_state);
    if (poll_err)
        return poll_err;
    if (sock_state == GP_SOCK_STATE_REFUSED) {
        Gpi_SetError(conn_ptr, GP_ERR_CODE_CONN_REFUSED, g_GpiErrConnRefused);
        Gpi_CallErrorCallback(conn_ptr, GP_ERR_SERVER, 1);
        return GP_ERR_SERVER;
    }
    if (sock_state == GP_SOCK_STATE_WAIT)
        return GP_ERR_OK;
    if (sock_state != GP_SOCK_STATE_CONNECTED)
        Upper7_AssertFailed(g_GpiStateConnExpr, g_GpiConnectFileName, g_GpiCheckConnectFuncName, GPI_ASSERT_CHECK_CONN_LINE);
    conn->connect_state = GP_CONN_STATE_CONNECTED;
    return GP_ERR_OK;
}
