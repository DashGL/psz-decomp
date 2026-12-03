// FUN_020c71d8 - readable. matched: src/arm9/FUN_020c71d8.c
/* Return the total number of elements stored across all buckets of a GameSpy hash table. */
#include "psz_upper_v2.h"

s32 GsTable_Count(GsHashTable *table)
{
    s32 bucket_idx;
    s32 total = 0;
    if (!table)
        Upper2_AssertFailed(g_GsTableParamName, g_GsHashTableFileName, g_GsTableCountFuncName, GS_TABLE_ASSERT_COUNT_LINE);
    if (!table)
        return 0;
    for (bucket_idx = 0; bucket_idx < table->num_buckets; bucket_idx++)
        total += GsArray_GetLength(table->buckets[bucket_idx]);
    return total;
}
