// FUN_020c8c80 - readable. matched: src/arm9/FUN_020c8c80.c
/* Decrement a profile's pending buddy request count and prune its auth signature if unused. */
#include "psz_upper_v7.h"

s32 Gp_DeleteBuddyRequest(GpiConnection **conn_ptr, s32 profile_id)
{
    GpiConnection *conn;
    GpiProfile *profile;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (conn->simulation)
        return GP_ERR_OK;
    if (conn->connect_state == GP_CONN_STATE_DISCONNECTED) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrDisconnected);
        return GP_ERR_PARAM;
    }
    if (!Gpi_GetProfile(conn_ptr, profile_id, &profile))
        return GP_ERR_OK;
    profile->request_count--;
    if (!conn->info_caching && profile->request_count <= 0) {
        GsMem_Free(profile->auth_sig);
        profile->auth_sig = 0;
        if (Gpi_CanFreeProfile(profile))
            Gpi_RemoveProfileNode(conn_ptr, profile);
    }
    return GP_ERR_OK;
}
