// FUN_020d1e34 - readable. matched: src/arm9/FUN_020d1e34.c
/* Fold a new sample into a numeric bucket's running average. */
#include "psz_upper_v8.h"

void *Gbucket_Avg(GbucketSet *set, const char *name, const void *sample)
{
    Gbucket *bucket = Gbucket_DoFind(set, name);
    if (!bucket)
        return 0;
    if (bucket->type == GBUCKET_TYPE_INT) {
        s32 *cur_int = UPPER8_AS_S32_PTR(Gbucket_GetValue(bucket));
        bucket->sample_count++;
        return Gbucket_SetValue(bucket, Gbucket_BoxInt((*UPPER8_AS_S32_PTR(sample) + bucket->sample_count * *cur_int) / bucket->sample_count));
    } else if (bucket->type == GBUCKET_TYPE_DOUBLE) {
        double *cur_dbl = UPPER8_AS_DOUBLE_PTR(Gbucket_GetValue(bucket));
        bucket->sample_count++;
        return Gbucket_SetValue(bucket, Gbucket_BoxDouble((*UPPER8_AS_DOUBLE_PTR(sample) + UPPER8_TO_DOUBLE(bucket->sample_count) * *cur_dbl) / UPPER8_TO_DOUBLE(bucket->sample_count)));
    } else
        return Gbucket_GetValue(bucket);
}
