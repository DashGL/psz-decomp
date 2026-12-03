// FUN_020c8e5c - readable. matched: src/arm9/FUN_020c8e5c.c
/* Look up the buddy status index for a profile ID, or write -1 if the profile is not a buddy. */
#include "psz_upper_v7.h"

s32 Gp_GetBuddyIndex(GpiConnection **conn_ptr, s32 profile_id, s32 *out_index)
{
    GpiProfile *profile;
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (conn->simulation) {
        *out_index = 0;
        return GP_ERR_OK;
    }
    if (Gpi_GetProfile(conn_ptr, profile_id, &profile) && profile->buddy_status)
        *out_index = profile->buddy_status->status_code;
    else if (Gpi_GetProfile(conn_ptr, profile_id, &profile) && profile->buddy_status_info)
        *out_index = profile->buddy_status_info->status_code;
    else
        *out_index = -1;
    return GP_ERR_OK;
}
