// FUN_020cf5fc - readable. matched: src/arm9/FUN_020cf5fc.c
/* Reset profile counters and create the GPI profile hash table on a connection. */
#include "psz_upper_v2.h"

s32 Gpi_InitProfiles(GpiConnection **conn_ptr)
{
    GpiConnection *conn = *conn_ptr;
    conn->num_buddies = 0;
    conn->num_profiles = 0;
    conn->profile_table = GsTable_New(
        GP_PROFILE_ELEM_SIZE,
        GP_PROFILE_BUCKET_COUNT,
        UPPER2_AS_VOID_FN(Gpi_HashProfileId),
        UPPER2_AS_VOID_FN(Gpi_CompareProfileId),
        UPPER2_AS_VOID_FN(Gpi_FreeProfile));
    if (conn->profile_table)
        return 1;
    return 0;
}
