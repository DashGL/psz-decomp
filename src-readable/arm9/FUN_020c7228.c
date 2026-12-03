// FUN_020c7228 - readable. matched: src/arm9/FUN_020c7228.c
/* Insert or replace an element in the appropriate bucket of a GameSpy HashTable. */
#include "psz_upper_v7.h"

void GsTable_Enter(GsHashTable *table, void *elem)
{
    s32 bucket_idx;
    s32 slot_idx;
    if (!table)
        Upper7_AssertFailed(g_GsTableParamName, g_GsHashTableFileName, g_GsTableEnterFuncName, GS_TABLE_ASSERT_ENTER_LINE);
    if (!table)
        return;
    bucket_idx = table->hash_fn(elem, table->num_buckets);
    slot_idx = GsArray_Search(table->buckets[bucket_idx], elem, table->comp_fn, 0, 0);
    if (slot_idx == -1)
        GsArray_Append(table->buckets[bucket_idx], elem);
    else
        GsArray_FreeAndReplaceAt(table->buckets[bucket_idx], elem, slot_idx);
}
