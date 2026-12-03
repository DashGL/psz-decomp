// FUN_020d1f70 - readable. matched: src/arm9/FUN_020d1f70.c
/* Look up an entry by integer key in the given or default GBucket set. */
#include "psz_upper_v5.h"

void *Gbucket_DoFind(GbucketSet *set, s32 key_id)
{
    GbucketLookupKey lookup_key;
    if (!set)
        set = g_GbucketDefaultSets[1];
    if (!set)
        Upper5_AssertFail(g_GbucketAssertSetExpr, g_GbucketAssertFile, g_GbucketAssertDoFindFunc, GBUCKET_DOFIND_ASSERT_LINE);
    lookup_key.key = key_id;
    return GsTable_Lookup(set->table, &lookup_key);
}
