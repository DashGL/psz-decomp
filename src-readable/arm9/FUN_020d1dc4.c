// FUN_020d1dc4 - readable. matched: src/arm9/FUN_020d1dc4.c
/* Append a string suffix onto an existing string-typed GBucket entry and return the updated value. */
#include "psz_upper_v9.h"

char *Gbucket_Concat(void *set, const char *name, const char *suffix)
{
    Gbucket *bucket = Gbucket_DoFind(set, name);
    char *cur_str;
    s32 cur_len;
    char *combined;
    if (!bucket)
        return 0;
    if (bucket->type != GBUCKET_TYPE_STRING)
        Upper9_AssertFail(g_GbucketAssertStrExpr, g_GbucketAssertFile, g_GbucketAssertConcatFunc, GBUCKET_ASSERT_CONCAT_LINE);
    cur_str = Gbucket_GetValue(bucket);
    cur_len = Upper9_StrLen(cur_str);
    combined = Gs_Malloc(cur_len + Upper9_StrLen(suffix) + 1);
    Upper9_StrCpy(combined, cur_str);
    Upper9_StrCat(combined, suffix);
    Gbucket_SetValue(bucket, combined);
    Gs_Free(combined);
    return Gbucket_GetValue(bucket);
}
