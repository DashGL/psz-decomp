// FUN_020c8d00 - readable. matched: src/arm9/FUN_020c8d00.c
/* Retrieve the current buddy count for a GP connection (0 when disconnected). */
#include "psz_upper_v2.h"

s32 Gp_GetNumBuddies(GpiConnection **conn_ptr, u32 *out_count)
{
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (conn->disconnected) {
        *out_count = 0;
        return GP_ERR_OK;
    }
    *out_count = conn->num_buddies;
    return GP_ERR_OK;
}
