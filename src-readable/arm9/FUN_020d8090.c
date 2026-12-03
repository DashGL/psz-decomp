// FUN_020d8090 - readable. matched: src/arm9/FUN_020d8090.c
/* Lazily create and return the shared ServerBrowsing interned string hash table. */
#include "psz_upper_v5.h"

void *SbStringTable_GetOrCreate(void *unused_list)
{
    if (!g_SbStringTableSlots[2])
        g_SbStringTableSlots[2] = GsTable_New(
            SB_STR_TABLE_ELEM_SIZE,
            SB_STR_TABLE_BUCKETS,
            SB_STR_TABLE_CHAINS,
            UPPER5_AS_CALLBACK(SbStringEntry_Hash),
            UPPER5_AS_CALLBACK(SbStringEntry_Compare),
            UPPER5_AS_CALLBACK(SbStringEntry_Free));
    return g_SbStringTableSlots[2];
}
