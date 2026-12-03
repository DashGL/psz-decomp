// FUN_020c70b8 - readable. matched: src/arm9/FUN_020c70b8.c
/* Allocate and initialize a GameSpy bucketed hash table backed by per-bucket DArrays. */
#include "psz_game_v10.h"

G10HashTable *HashTable_Create(void *elem_size, int bucket_count, void *init_cap, int hash_fn, int cmp_fn, int free_fn)
{
    G10HashTable *table;
    int idx;

    if (!hash_fn)
        G10_AssertFail(G10_HtAssertHashFn, G10_HtAssertMsg, G10_HtAssertFile, 0x38);
    if (!cmp_fn)
        G10_AssertFail(G10_HtAssertCmpFn, G10_HtAssertMsg, G10_HtAssertFile, 0x39);
    if (!elem_size)
        G10_AssertFail(G10_HtAssertElemSize, G10_HtAssertMsg, G10_HtAssertFile, 0x3a);
    if (!bucket_count)
        G10_AssertFail(G10_HtAssertNumBuckets, G10_HtAssertMsg, G10_HtAssertFile, 0x3b);
    table = G10_GsMalloc(sizeof(G10HashTable));
    if (!table)
        G10_AssertFail(G10_HtAssertAllocTable, G10_HtAssertMsg, G10_HtAssertFile, 0x3e);
    table->buckets = G10_GsMalloc(bucket_count << 2);
    if (!table->buckets)
        G10_AssertFail(G10_HtAssertAllocBuckets, G10_HtAssertMsg, G10_HtAssertFile, 0x41);
    for (idx = 0; idx < bucket_count; idx++)
        table->buckets[idx] = G10_DARRAY_NEW_TYPED(elem_size, init_cap, free_fn);
    table->num_buckets = bucket_count;
    table->free_fn = free_fn;
    table->cmp_fn = cmp_fn;
    table->hash_fn = hash_fn;
    return table;
}
