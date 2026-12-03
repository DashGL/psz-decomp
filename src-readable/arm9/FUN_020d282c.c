// FUN_020d282c - readable. matched: src/arm9/FUN_020d282c.c
/* Format a player-scoped key and apply a 64-bit GStats bucket operation. */
#include "psz_upper_v5.h"

s64 Gstats_PlayerDoubleOp(GstatsGame *game, const char *base_name, GstatsBucketDoubleFn op, s64 value, s32 player_index)
{
    char key_buf[GSTATS_KEY_BUF_SIZE];
    s32 mapped_idx = Gstats_TranslateTeamIndex(game, player_index);
    Upper5_SprintfStrInt(key_buf, g_GstatsPlayerKeyFmt, base_name, mapped_idx);
    return Gstats_BucketDoubleOp(game, key_buf, op, value, player_index);
}
