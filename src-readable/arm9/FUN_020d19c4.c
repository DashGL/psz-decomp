// FUN_020d19c4 - readable. matched: src/arm9/FUN_020d19c4.c
/* Poll a non-blocking GP socket for connection completion or error. */
#include "psz_upper_v8.h"

s32 Gpi_CheckConnectStatus(void *conn, s32 sock, s32 *out_status)
{
    s32 write_ready = 0;
    s32 error_flag = 0;
    s32 poll_res = Gs_CanReceiveOrSend(sock, 0, &write_ready, &error_flag);
    if (poll_res == -1) {
        Gpi_SetError(conn, GPI_CONNECT_ERR_CODE, g_GpiConnectErrMsg);
        Gpi_CallErrorCallback(conn, GPI_CONNECT_ERR_RESULT, 1);
        return GPI_CONNECT_ERR_RESULT;
    }
    if (poll_res > 0) {
        if (error_flag) {
            *out_status = GPI_CONNECT_STATUS_CONNECTED;
            return 0;
        }
        if (write_ready) {
            *out_status = GPI_CONNECT_STATUS_FAILED;
            return 0;
        }
    }
    *out_status = GPI_CONNECT_STATUS_PENDING;
    return 0;
}
