// FUN_020c9190 - readable. matched: src/arm9/FUN_020c9190.c
/* Validate GP state and initiate buddy authorization revocation, or fire simulated callback. */
#include "psz_upper_v7.h"

s32 Gp_RevokeBuddyAuthorization(GpiConnection **conn_ptr, s32 profile_id, s32 blocking, s32 unused_flag,
                                void (*callback)(void *, s32 *, s32), s32 user_param)
{
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (!callback) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrNoCallback);
        return GP_ERR_PARAM;
    }
    if (conn->connect_state == GP_CONN_STATE_DISCONNECTED) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrDisconnected);
        return GP_ERR_PARAM;
    }
    if (conn->simulation) {
        s32 sim_resp[3] = {0};
        callback(conn_ptr, sim_resp, user_param);
        return GP_ERR_OK;
    }
    return Gpi_RevokeBuddyInternal(conn_ptr, profile_id, blocking, unused_flag, UPPER7_FN_TO_VOIDPTR(callback), user_param);
}
