// FUN_020d1c58 - readable. matched: src/arm9/FUN_020d1c58.c
/* Add an integer or double value to a bucket, or concatenate if it holds a string. */
#include "psz_upper_v8.h"

void *Gbucket_Add(GbucketSet *set, const char *name, const void *delta)
{
    Gbucket *bucket = Gbucket_DoFind(set, name);
    if (!bucket)
        return 0;
    if (bucket->type == GBUCKET_TYPE_INT)
        return Gbucket_SetValue(bucket, Gbucket_BoxInt(*UPPER8_AS_S32_PTR(delta) + *UPPER8_AS_S32_PTR(Gbucket_GetValue(bucket))));
    if (bucket->type == GBUCKET_TYPE_DOUBLE)
        return Gbucket_SetValue(bucket, Gbucket_BoxDouble(*UPPER8_AS_DOUBLE_PTR(delta) + *UPPER8_AS_DOUBLE_PTR(Gbucket_GetValue(bucket))));
    return Gbucket_Concat(set, name, delta);
}
