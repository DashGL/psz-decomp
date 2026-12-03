// FUN_020c70a0 - readable. matched: src/arm9/FUN_020c70a0.c
/* Create a GameSpy hash table with the default initial chain capacity of 4. */
#include "psz_upper_v2.h"

GsHashTable *GsTable_New(s32 elem_size, s32 num_buckets, void *hash_fn, void *compare_fn, void *free_fn)
{
    return GsTable_NewInternal(elem_size, num_buckets, GS_TABLE_DEFAULT_CHAINS, hash_fn, compare_fn, free_fn);
}
