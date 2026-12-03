// FUN_020c8b1c - readable. matched: src/arm9/FUN_020c8b1c.c
/* Sanitize a buddy request reason string and append an \addbuddy\ command to the GP output buffer. */
#include "psz_upper_v7.h"

s32 Gp_SendBuddyRequest(void **conn_ptr, s32 target_profile_id, const char *reason_text)
{
    GpiConnection *conn;
    char sanitized_reason[GP_REASON_MAX_LEN];
    s32 char_idx;

    if (!conn_ptr || !*conn_ptr)
        return GP_ERR_PARAM;
    conn = *conn_ptr;
    if (conn->simulation)
        return GP_ERR_OK;
    if (conn->connect_state == GP_CONN_STATE_DISCONNECTED) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrDisconnected);
        return GP_ERR_PARAM;
    }
    if (!reason_text) {
        Gpi_SetErrorString(conn_ptr, UPPER7_GP_DISCONN_SUBSTR(GP_OFF_REASON_ERR));
        return GP_ERR_PARAM;
    }
    Gpi_StrNCopyZ(sanitized_reason, reason_text, GP_REASON_MAX_LEN);
    for (char_idx = 0; sanitized_reason[char_idx]; char_idx++) {
        if (sanitized_reason[char_idx] == '\\')
            sanitized_reason[char_idx] = '/';
    }
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, UPPER7_GP_DISCONN_SUBSTR(GP_OFF_ADDBUDDY_CMD));
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, UPPER7_GP_DISCONN_SUBSTR(GP_OFF_ADDBUDDY_SESSKEY));
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, conn->sess_key);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, UPPER7_GP_DISCONN_SUBSTR(GP_OFF_ADDBUDDY_NEWPID));
    Gpi_AppendInt(conn_ptr, &conn->socket_out_buf, target_profile_id);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, UPPER7_GP_DISCONN_SUBSTR(GP_OFF_ADDBUDDY_REASON));
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, sanitized_reason);
    Gpi_AppendString(conn_ptr, &conn->socket_out_buf, UPPER7_GP_DISCONN_SUBSTR(GP_OFF_ADDBUDDY_FINAL));
    return GP_ERR_OK;
}
