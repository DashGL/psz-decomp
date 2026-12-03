// FUN_020cf8a0 - readable. matched: src/arm9/FUN_020cf8a0.c
/* Look up a profile record in the GPI connection's profile hash table. */
#include "psz_upper_v1.h"

s32 Gpi_FindProfileByKey(GpiConnection **conn_handle, void *profile_key)
{
    return GsTable_Lookup((*conn_handle)->profile_table, profile_key);
}
