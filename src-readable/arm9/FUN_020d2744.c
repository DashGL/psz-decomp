// FUN_020d2744 - readable. matched: src/arm9/FUN_020d2744.c
/* Format a team-scoped key and apply an integer GStats bucket operation. */
#include "psz_upper_v5.h"

s32 Gstats_TeamIntOp(GstatsGame *game, const char *base_name, GstatsBucketIntFn op, s32 value, s32 team_index)
{
    char key_buf[GSTATS_KEY_BUF_SIZE];
    s32 mapped_idx = Gstats_TranslatePlayerIndex(game, team_index);
    Upper5_SprintfStrInt(key_buf, g_GstatsTeamKeyFmt, base_name, mapped_idx);
    return Gstats_BucketIntOp(game, key_buf, op, value, team_index);
}
