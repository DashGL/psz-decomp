// FUN_0203e31c - readable. matched: src/arm9/FUN_0203e31c.c
/* Copy a 55-byte player network sync record field-by-field and return the destination pointer. */
#include <psz_stage_v5.h>

PlayerNetSyncRecV5 *PlayerNetSync_CopyRecordV5(PlayerNetSyncRecV5 *dst, const PlayerNetSyncRecV5 *src)
{
    dst->header[0] = src->header[0];
    dst->header[1] = src->header[1];
    dst->header[2] = src->header[2];
    dst->stats[0] = src->stats[0];
    dst->stats[1] = src->stats[1];
    dst->stats[2] = src->stats[2];
    dst->stats[3] = src->stats[3];
    dst->stats[4] = src->stats[4];
    dst->stats[5] = src->stats[5];
    dst->stats[6] = src->stats[6];
    dst->stats[7] = src->stats[7];
    dst->flag_a = src->flag_a;
    dst->block_a = src->block_a;
    dst->block_b = src->block_b;
    dst->flag_b = src->flag_b;
    dst->block_c = src->block_c;
    dst->tail_flag = src->tail_flag;
    return dst;
}
