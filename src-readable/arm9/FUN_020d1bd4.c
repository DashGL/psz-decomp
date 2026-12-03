// FUN_020d1bd4 - readable. matched: src/arm9/FUN_020d1bd4.c
/* Create and insert a new typed bucket entry into a GBucket set and return its value pointer. */
#include "psz_upper_v8.h"

void *Gbucket_New(GbucketSet *set, const char *name, s32 type, const void *initial_value)
{
    Gbucket entry;
    if (!set)
        set = g_GbucketGlobals.current_set;
    if (!set)
        Upper8_AssertFail(g_GbucketAssertSetExpr, g_GbucketAssertFile, g_GbucketAssertNewFunc, GBUCKET_ASSERT_NEW_LINE);
    entry.name = Gs_StrDup(name);
    entry.value.int_val = 0;
    entry.sample_count = 1;
    entry.type = type;
    Gbucket_SetValue(&entry, initial_value);
    Gs_TableEnter(set->table, &entry);
    return Gbucket_GetValue(Gbucket_DoFind(set, name));
}
