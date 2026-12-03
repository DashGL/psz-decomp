// FUN_020cf984 - readable. matched: src/arm9/FUN_020cf984.c
/* Map over a GPI connection's profiles to locate the profile at target_index. */
#include "psz_upper_v2.h"

s32 Gpi_FindProfileByIndex(GpiConnection **conn_ptr, s32 target_index)
{
    GpiProfileIndexQuery query;
    query.target_index = target_index;
    query.found_profile = 0;
    Gpi_MapProfiles(conn_ptr, Gpi_FindProfileByIndexCb, &query);
    return query.found_profile;
}
