// FUN_020d1d10 - readable. matched: src/arm9/FUN_020d1d10.c
/* Multiply an existing numeric bucket by an integer or double factor. */
#include "psz_upper_v8.h"

void *Gbucket_Mult(GbucketSet *set, const char *name, const void *factor)
{
    Gbucket *bucket = Gbucket_DoFind(set, name);
    if (!bucket)
        return 0;
    if (bucket->type == GBUCKET_TYPE_INT) {
        s32 *cur_int = UPPER8_AS_S32_PTR(Gbucket_GetValue(bucket));
        return Gbucket_SetValue(bucket, Gbucket_BoxInt(*UPPER8_AS_S32_PTR(factor) * *cur_int));
    }
    if (bucket->type == GBUCKET_TYPE_DOUBLE) {
        double *cur_dbl = UPPER8_AS_DOUBLE_PTR(Gbucket_GetValue(bucket));
        return Gbucket_SetValue(bucket, Gbucket_BoxDouble(*UPPER8_AS_DOUBLE_PTR(factor) * *cur_dbl));
    }
    return Gbucket_GetValue(bucket);
}
