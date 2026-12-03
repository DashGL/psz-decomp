// FUN_020d277c - readable. matched: src/arm9/FUN_020d277c.c
/* Format a team-scoped key and apply a 64-bit GStats bucket operation. */
#include "psz_upper_v5.h"

s64 Gstats_TeamDoubleOp(GstatsGame *game, const char *base_name, GstatsBucketDoubleFn op, s64 value, s32 team_index)
{
    char key_buf[GSTATS_KEY_BUF_SIZE];
    s32 mapped_idx = Gstats_TranslatePlayerIndex(game, team_index);
    Upper5_SprintfStrInt(key_buf, g_GstatsTeamKeyFmt, base_name, mapped_idx);
    return Gstats_BucketDoubleOp(game, key_buf, op, value, team_index);
}
