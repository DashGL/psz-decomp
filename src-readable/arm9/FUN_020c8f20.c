// FUN_020c8f20 - readable. matched: src/arm9/FUN_020c8f20.c
/* Send a buddy notification/message after validating GP connection state. */
#include "psz_upper_v2.h"

s32 Gp_SendBuddyMessage(GpiConnection **conn_ptr, s32 profile_id)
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
    {
        s32 status = Gpi_SendBuddyMessageInternal(conn_ptr, profile_id, 1);
        if (status)
            return status;
    }
    return GP_ERR_OK;
}
