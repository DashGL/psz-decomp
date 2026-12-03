// FUN_020d27bc - readable. matched: src/arm9/FUN_020d27bc.c
/* Format a team-scoped key and apply a string GStats bucket operation. */
#include "psz_upper_v5.h"

const char *Gstats_TeamStringOp(GstatsGame *game, const char *base_name, GstatsBucketStrFn op, const char *value, s32 team_index)
{
    char key_buf[GSTATS_KEY_BUF_SIZE];
    s32 mapped_idx = Gstats_TranslatePlayerIndex(game, team_index);
    Upper5_SprintfStrInt(key_buf, g_GstatsTeamKeyFmt, base_name, mapped_idx);
    return Gstats_BucketStringOp(game, key_buf, op, value, team_index);
}
