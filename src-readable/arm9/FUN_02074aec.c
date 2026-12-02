// FUN_02074aec - readable. matched: src/arm9/FUN_02074aec.c
/* Copy a 64-byte networked player stats record field-by-field and return the destination pointer. */
#include <psz_game_v6.h>

G6NetPlayerStats *NetPlayerStats_Copy(G6NetPlayerStats *dst_stats, const G6NetPlayerStats *src_stats)
{
    dst_stats->field_a = src_stats->field_a;
    dst_stats->h04 = src_stats->h04;
    dst_stats->h06 = src_stats->h06;
    dst_stats->field_b = src_stats->field_b;
    dst_stats->h0c = src_stats->h0c;
    dst_stats->h0e = src_stats->h0e;
    dst_stats->h10 = src_stats->h10;
    dst_stats->h12 = src_stats->h12;
    dst_stats->h14 = src_stats->h14;
    dst_stats->h16 = src_stats->h16;
    dst_stats->h18 = src_stats->h18;
    dst_stats->blk_a = src_stats->blk_a;
    dst_stats->blk_b = src_stats->blk_b;
    dst_stats->h32 = src_stats->h32;
    dst_stats->h34 = src_stats->h34;
    dst_stats->h36 = src_stats->h36;
    dst_stats->blk_c = src_stats->blk_c;
    return dst_stats;
}
