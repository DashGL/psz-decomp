// FUN_020c8ec8 - readable. matched: src/arm9/FUN_020c8ec8.c
/* Return 1 if the specified profile ID currently has an active GP buddy status record. */
#include "psz_upper_v7.h"

s32 Gp_IsBuddy(GpiConnection **conn_ptr, u32 profile_id)
{
    GpiProfile *profile;
    if (!conn_ptr || !*conn_ptr)
        return 0;
    if ((*conn_ptr)->simulation)
        return 0;
    if (Gpi_GetProfile(conn_ptr, profile_id, &profile) && profile->buddy_status)
        return 1;
    if (Gpi_GetProfile(conn_ptr, profile_id, &profile) && profile->buddy_status_info)
        return 1;
    return 0;
}
