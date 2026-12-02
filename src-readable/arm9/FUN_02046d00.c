// FUN_02046d00 - readable. matched: src/arm9/FUN_02046d00.c
/* Copy a full 100-byte attack descriptor record field-by-field and return the destination pointer. */
#include <psz_stage_v5.h>

AtkDescFullV5 *AtkDesc_CopyFullV5(AtkDescFullV5 *dst, AtkDescFullV5 *src)
{
    dst->kind_a = src->kind_a;
    dst->kind_b = src->kind_b;
    dst->coeffs = src->coeffs;
    dst->word0 = src->word0;
    dst->word1 = src->word1;
    dst->word2 = src->word2;
    dst->word3 = src->word3;
    dst->vec_a = src->vec_a;
    dst->vec_b = src->vec_b;
    dst->half0 = src->half0;
    dst->half1 = src->half1;
    dst->half2 = src->half2;
    dst->half3 = src->half3;
    dst->ext0 = src->ext0;
    dst->ext1 = src->ext1;
    dst->ext2 = src->ext2;
    dst->ext3 = src->ext3;
    dst->ext4 = src->ext4;
    dst->ext5 = src->ext5;
    dst->ext6 = src->ext6;
    dst->ext7 = src->ext7;
    dst->tail_id = src->tail_id;
    return dst;
}
