// FUN_020d2648 - readable. matched: src/arm9/FUN_020d2648.c
/* Translate a local player index using the GStats game player-ID array, falling back to the global game. */
#include "psz_upper_v3.h"

u32 Gstats_TranslatePlayerIndex(GstatsGame *game, s32 player_index)
{
    if (!game)
        game = g_GstatsGlobalState[4];
    if (!game)
        return UPPER_TO_U32(player_index);
    return UPPER_ARRAY_NTH_U32(game->player_ids, player_index);
}
