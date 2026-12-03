// FUN_020c8a4c - readable. matched: src/arm9/FUN_020c8a4c.c
/* Validate GP profile-info request arguments and dispatch lookup or simulated callback. */
#include "psz_upper_v7.h"

s32 Gp_GetInfo(GpiConnection **conn_ptr, s32 profile_id, s32 check_cache, s32 blocking,
               void (*callback)(void *, void *, s32), s32 user_param)
{
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr) || !profile_id)
        return GP_ERR_PARAM;
    if (!callback) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrNoCallback);
        return GP_ERR_PARAM;
    }
    if (conn->simulation) {
        s32 sim_info[129] = {0};
        callback(conn_ptr, sim_info, user_param);
        return GP_ERR_OK;
    }
    if (conn->connect_state == GP_CONN_STATE_DISCONNECTED) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrDisconnected);
        return GP_ERR_PARAM;
    }
    return Gpi_GetInfoInternal(conn_ptr, profile_id, check_cache, blocking, callback, user_param);
}
