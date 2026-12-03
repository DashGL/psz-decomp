// FUN_020c73a0 - readable. matched: src/arm9/FUN_020c73a0.c
/* Safely iterate buckets backwards until predicate returns 0, returning the matching element. */
#include "psz_upper_v2.h"

void *GsTable_MapSafe2(GsHashTable *table, GsArrayMap2Fn predicate, void *context)
{
    s32 bucket_idx;
    if (!predicate)
        Upper2_AssertFailed(g_GsFnParamName, g_GsHashTableFileName, g_GsTableMapSafe2FuncName, GS_TABLE_ASSERT_MAP2_LINE);
    for (bucket_idx = 0; bucket_idx < table->num_buckets; bucket_idx++) {
        void *match = GsArray_MapBackwards2(table->buckets[bucket_idx], predicate, context);
        if (match)
            return match;
    }
    return 0;
}
