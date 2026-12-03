// FUN_020c735c - readable. matched: src/arm9/FUN_020c735c.c
/* Safely iterate every bucket of a GameSpy hash table backwards with visitor. */
#include "psz_upper_v2.h"

void GsTable_MapSafe(GsHashTable *table, GsArrayMapFn visitor, void *context)
{
    if (!visitor)
        Upper2_AssertFailed(g_GsFnParamName, g_GsHashTableFileName, g_GsTableMapSafeFuncName, GS_TABLE_ASSERT_MAP_LINE);
    {
        s32 bucket_idx = 0;
        for (; bucket_idx < table->num_buckets; bucket_idx++)
            GsArray_MapBackwards(table->buckets[bucket_idx], visitor, context);
    }
}
