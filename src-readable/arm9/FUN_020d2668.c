// FUN_020d2668 - readable. matched: src/arm9/FUN_020d2668.c
/* Translate a local team index using the GStats game team-ID array, falling back to the global game. */
#include "psz_upper_v3.h"

u32 Gstats_TranslateTeamIndex(GstatsGame *game, s32 team_index)
{
    if (!game)
        game = g_GstatsGlobalState[4];
    if (!game)
        return UPPER_TO_U32(team_index);
    return UPPER_ARRAY_NTH_U32(game->team_ids, team_index);
}
