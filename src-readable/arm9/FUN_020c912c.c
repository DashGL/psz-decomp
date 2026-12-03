// FUN_020c912c - readable. matched: src/arm9/FUN_020c912c.c
/* Validate GP connection state and send a standard buddy message to the target profile ID. */
#include "psz_upper_v7.h"

s32 Gp_SendBuddyMessageEx(GpiConnection **conn_ptr, u32 profile_id, const void *message)
{
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (conn->simulation)
        return GP_ERR_OK;
    if (conn->connect_state == GP_CONN_STATE_DISCONNECTED) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrDisconnected);
        return GP_ERR_PARAM;
    }
    if (!message) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrInvalidMessage);
        return GP_ERR_PARAM;
    }
    return Gpi_SendBuddyMessageInternal(conn_ptr, profile_id, GP_BM_TYPE_MESSAGE, message, 0, 0);
}
