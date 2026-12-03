// FUN_020c8ae0 - readable. matched: src/arm9/FUN_020c8ae0.c
/* Deny a pending GP buddy request after validating connection state. */
#include "psz_upper_v2.h"

s32 Gp_DenyBuddyRequest(GpiConnection **conn_ptr, s32 profile_id, s32 reason)
{
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (conn->disconnected)
        return GP_ERR_OK;
    if (conn->connect_state == GP_CONN_STATE_DISCONNECTED) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrDisconnected);
        return GP_ERR_PARAM;
    }
    return Gpi_DenyBuddyRequestInternal(conn_ptr, profile_id, reason);
}
