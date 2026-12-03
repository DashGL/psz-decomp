// FUN_020d286c - readable. matched: src/arm9/FUN_020d286c.c
/* Format a player-scoped key and apply a string GStats bucket operation. */
#include "psz_upper_v5.h"

const char *Gstats_PlayerStringOp(GstatsGame *game, const char *base_name, GstatsBucketStrFn op, const char *value, s32 player_index)
{
    char key_buf[GSTATS_KEY_BUF_SIZE];
    s32 mapped_idx = Gstats_TranslateTeamIndex(game, player_index);
    Upper5_SprintfStrInt(key_buf, g_GstatsPlayerKeyFmt, base_name, mapped_idx);
    return Gstats_BucketStringOp(game, key_buf, op, value, player_index);
}
