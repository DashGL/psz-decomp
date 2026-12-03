// FUN_020d1f0c - readable. matched: src/arm9/FUN_020d1f0c.c
/* Assign a new typed value to a bucket, replacing any owned string copy. */
#include "psz_upper_v8.h"

void *Gbucket_SetValue(Gbucket *bucket, const void *new_value)
{
    s32 kind = bucket->type;
    if (kind == GBUCKET_TYPE_INT)
        bucket->value.int_val = *UPPER8_AS_S32_PTR(new_value);
    else if (kind == GBUCKET_TYPE_DOUBLE)
        bucket->value.dbl_words = *(const GbucketDoubleWords *)new_value;
    else if (kind == GBUCKET_TYPE_STRING) {
        if (bucket->value.ptr_val)
            Gs_Free(bucket->value.ptr_val);
        bucket->value.ptr_val = !new_value ? 0 : Gbucket_BoxString(Gs_StrDup(new_value));
    }
    return Gbucket_GetValue(bucket);
}
