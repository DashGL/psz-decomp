// FUN_020c718c - readable. matched: src/arm9/FUN_020c718c.c
/* Free all bucket arrays, the bucket pointer array, and the GameSpy hash table header. */
#include "psz_upper_v2.h"

void GsTable_Free(GsHashTable *table)
{
    s32 bucket_idx;
    if (!table)
        Upper2_AssertFailed(g_GsTableParamName, g_GsHashTableFileName, g_GsTableFreeFuncName, GS_TABLE_ASSERT_FREE_LINE);
    if (!table)
        return;
    for (bucket_idx = 0; bucket_idx < table->num_buckets; bucket_idx++)
        GsArray_Free(table->buckets[bucket_idx]);
    GsMem_Free(table->buckets);
    GsMem_Free(table);
}
