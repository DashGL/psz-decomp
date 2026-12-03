// FUN_020c8f64 - readable. matched: src/arm9/FUN_020c8f64.c
/* Sanitize and update the local GameSpy GP presence status and location strings, queuing a server status packet if changed. */
#include "psz_game_v10.h"

int GpConn_SetStatus(G10GpConn *conn, int status_code, const char *status_str, const char *loc_str)
{
    G10GpConnInner *inner;
    char clean_status[G10_GP_STATUS_STR_SIZE], clean_loc[G10_GP_STATUS_STR_SIZE];
    int idx;

    if (!conn || !(inner = conn->inner))
        return G10_GP_ERR_BAD_PARAM;
    if (inner->simulation)
        return G10_GP_RESULT_OK;
    if (inner->connect_state == G10_GP_CONNECT_STATE_DISCONN) {
        G10_GpSetErrorString(conn, G10_GpErrDisconnected);
        return G10_GP_ERR_BAD_PARAM;
    }
    if (!status_str) {
        G10_GpSetErrorString(conn, G10_GpErrNullStatusStr);
        return G10_GP_ERR_BAD_PARAM;
    }
    if (!loc_str) {
        G10_GpSetErrorString(conn, G10_GpErrNullLocStr);
        return G10_GP_ERR_BAD_PARAM;
    }
    G10_GpCopyStrSafe(clean_status, status_str, G10_GP_STATUS_STR_SIZE);
    for (idx = 0; clean_status[idx] != '\0'; idx++) {
        if (clean_status[idx] == '\\')
            clean_status[idx] = '/';
    }
    G10_GpCopyStrSafe(clean_loc, loc_str, G10_GP_STATUS_STR_SIZE);
    for (idx = 0; clean_loc[idx] != '\0'; idx++) {
        if (clean_loc[idx] == '\\')
            clean_loc[idx] = '/';
    }
    if (status_code == inner->last_status_code &&
        !G10_StrCmp(clean_status, inner->last_status_str) &&
        !G10_StrCmp(clean_loc, inner->last_loc_str))
        return G10_GP_RESULT_OK;
    inner->last_status_code = status_code;
    G10_GpCopyStrSafe(inner->last_status_str, clean_status, G10_GP_STATUS_STR_SIZE);
    G10_GpCopyStrSafe(inner->last_loc_str, clean_loc, G10_GP_STATUS_STR_SIZE);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagStatus);
    G10_GpBufAppendInt(conn, &inner->send_buf, status_code);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagSessKey);
    G10_GpBufAppendInt(conn, &inner->send_buf, inner->sess_key);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagStatusStr);
    G10_GpBufAppendStr(conn, &inner->send_buf, clean_status);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagLocStr);
    G10_GpBufAppendStr(conn, &inner->send_buf, clean_loc);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagStatusFinal);
    return G10_GP_RESULT_OK;
}
