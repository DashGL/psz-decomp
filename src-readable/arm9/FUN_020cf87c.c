// FUN_020cf87c - readable. matched: src/arm9/FUN_020cf87c.c
/* Look up a GPI profile by ID and remove it from the connection's profile hash table if present. */
#include "psz_upper_v2.h"

void Gpi_RemoveProfile(GpiConnection **conn_ptr, s32 profile_id)
{
    GpiProfile *found_profile;
    GpiConnection *conn = *conn_ptr;
    if (Gpi_GetProfile(conn_ptr, profile_id, &found_profile))
        GsTable_Remove(conn->profile_table, found_profile);
}
