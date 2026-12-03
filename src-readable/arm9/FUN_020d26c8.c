// FUN_020d26c8 - readable. matched: src/arm9/FUN_020d26c8.c
/* Apply a 64-bit bucket operation on a GStats game, creating the bucket if absent. */
#include "psz_upper_v5.h"

s64 Gstats_BucketDoubleOp(GstatsGame *game, const char *name, GstatsBucketDoubleFn op, s64 value, s32 extra)
{
    s64 *entry_ptr;
    if (!game)
        game = g_GstatsState.current_game;
    if (!game)
        entry_ptr = &value;
    else {
        entry_ptr = op(game->buckets, name, &value);
        if (!entry_ptr)
            entry_ptr = Gbucket_SetValue(game->buckets, name, GSTATS_BUCKET_TYPE_DOUBLE, &value);
    }
    return *entry_ptr;
}
