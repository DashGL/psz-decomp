// FUN_020d1cb8 - readable. matched: src/arm9/FUN_020d1cb8.c
/* Subtract an integer or double value from an existing numeric bucket. */
#include "psz_upper_v8.h"

void *Gbucket_Sub(GbucketSet *set, const char *name, const void *subtrahend)
{
    Gbucket *bucket = Gbucket_DoFind(set, name);
    if (!bucket)
        return 0;
    if (bucket->type == GBUCKET_TYPE_INT) {
        s32 *cur_int = UPPER8_AS_S32_PTR(Gbucket_GetValue(bucket));
        return Gbucket_SetValue(bucket, Gbucket_BoxInt(*cur_int - *UPPER8_AS_S32_PTR(subtrahend)));
    }
    if (bucket->type == GBUCKET_TYPE_DOUBLE) {
        double *cur_dbl = UPPER8_AS_DOUBLE_PTR(Gbucket_GetValue(bucket));
        return Gbucket_SetValue(bucket, Gbucket_BoxDouble(*cur_dbl - *UPPER8_AS_DOUBLE_PTR(subtrahend)));
    }
    return Gbucket_GetValue(bucket);
}
