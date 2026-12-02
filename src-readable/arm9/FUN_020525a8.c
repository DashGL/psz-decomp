// FUN_020525a8 - readable. matched: src/arm9/FUN_020525a8.c
/* Copy a 12-byte knockback vector via an 8-byte block copy plus trailing word and return dst. */
#include <psz_gameplay_v2.h>

KnockbackVec3 *BattleKnockback_CopyVec3(KnockbackVec3 *dst_vec, const KnockbackVec3 *src_vec)
{
    dst_vec->head = src_vec->head;
    dst_vec->z = src_vec->z;
    return dst_vec;
}
