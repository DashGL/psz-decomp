// FUN_020d270c - readable. matched: src/arm9/FUN_020d270c.c
/* Apply a string bucket operation on a GStats game, creating the bucket if absent. */
#include "psz_upper_v5.h"

const char *Gstats_BucketStringOp(GstatsGame *game, const char *name, GstatsBucketStrFn op, const char *value, s32 extra)
{
    const char *result_str;
    if (!game)
        game = g_GstatsState.current_game;
    if (!game)
        return value;
    result_str = op(game->buckets, name, value);
    if (!result_str)
        result_str = Gbucket_SetValue(game->buckets, name, GSTATS_BUCKET_TYPE_STRING, value);
    return result_str;
}
