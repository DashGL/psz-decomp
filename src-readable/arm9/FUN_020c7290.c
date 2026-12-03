// FUN_020c7290 - readable. matched: src/arm9/FUN_020c7290.c
/* Remove a matching element from a GameSpy HashTable bucket, returning 1 if removed. */
#include "psz_upper_v7.h"

s32 GsTable_Remove(GsHashTable *table, void *key)
{
    s32 bucket_idx;
    s32 slot_idx;
    if (!table)
        Upper7_AssertFailed(g_GsTableParamName, g_GsHashTableFileName, g_GsTableRemoveFuncName, GS_TABLE_ASSERT_REMOVE_LINE);
    if (!table)
        return 0;
    bucket_idx = table->hash_fn(key, table->num_buckets);
    slot_idx = GsArray_Search(table->buckets[bucket_idx], key, table->comp_fn, 0, 0);
    if (slot_idx == -1)
        return 0;
    GsArray_FreeAndDeleteAt(table->buckets[bucket_idx], slot_idx);
    return 1;
}
