// FUN_020d2688 - readable. matched: src/arm9/FUN_020d2688.c
/* Apply an integer bucket operation on a GStats game, creating the bucket if absent. */
#include "psz_upper_v5.h"

s32 Gstats_BucketIntOp(GstatsGame *game, const char *name, GstatsBucketIntFn op, s32 value, ...)
{
    s32 *entry_ptr;
    if (!game)
        game = g_GstatsState.current_game;
    if (!game)
        entry_ptr = &value;
    else {
        entry_ptr = op(game->buckets, name, &value);
        if (!entry_ptr)
            entry_ptr = Gbucket_SetValue(game->buckets, name, GSTATS_BUCKET_TYPE_INT, &value);
    }
    return *entry_ptr;
}
