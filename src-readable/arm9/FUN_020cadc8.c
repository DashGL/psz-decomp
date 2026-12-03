// FUN_020cadc8 - readable. matched: src/arm9/FUN_020cadc8.c
/* Authorize a pending buddy request for a profile ID and prune its cached signature when done. */
#include "psz_upper_v7.h"

s32 Gpi_AuthorizeBuddyInternal(GpiConnection **conn_ptr, s32 profile_id)
{
    GpiProfile *profile;
    GpiConnection *conn = *conn_ptr;
    s32 auth_err;
    if (!Gpi_GetProfile(conn_ptr, profile_id, &profile)) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrInvalidProfile);
        return GP_ERR_PARAM;
    }
    if (!profile->auth_sig) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrInvalidProfile);
        return GP_ERR_PARAM;
    }
    auth_err = Gpi_SendAuthAdd(conn_ptr, profile);
    if (auth_err == 0) {
        profile->request_count--;
        if (!conn->info_caching && profile->request_count <= 0) {
            GsMem_Free(profile->auth_sig);
            profile->auth_sig = 0;
            if (Gpi_CanFreeProfile(profile))
                Gpi_RemoveProfileNode(conn_ptr, profile);
        }
        auth_err = GP_ERR_OK;
    }
    return auth_err;
}
