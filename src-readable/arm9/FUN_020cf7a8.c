// FUN_020cf7a8 - readable. matched: src/arm9/FUN_020cf7a8.c
/* Look up a GPI profile by ID in the connection hash table, optionally storing it in out_profile. */
#include "psz_upper_v2.h"

s32 Gpi_GetProfile(GpiConnection **conn_ptr, s32 profile_id, GpiProfile **out_profile)
{
    GpiProfileLookupKey key;
    GpiConnection *conn = *conn_ptr;
    GpiProfile *found;
    key.profile_id = profile_id;
    found = GsTable_Lookup(conn->profile_table, &key);
    if (out_profile)
        *out_profile = found;
    if (found)
        return 1;
    return 0;
}
