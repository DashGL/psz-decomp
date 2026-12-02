// FUN_020a93a8 - readable. matched: src/arm9/FUN_020a93a8.c
/* Snapshot the active field player's combat stats and return 1 when current HP is below 33% of max HP. */
#include <psz_ui_v6.h>

#pragma opt_common_subs off
s32 FieldPlayer_IsHpBelowThird(void)
{
    PlayerHealthSnap health_snap;
    PlayerStatsSnap stats_snap;
    FieldPlayerHpView *player = g_ActiveFieldPlayerUnk;
    s32 is_low = 0;

    if (player) {
        PlayerStatsSnap *src_stats = &player->stats;
        UiV6_CopyVec4Words(stats_snap.vec_a, src_stats->vec_a);
        UiV6_CopyVec4Words(stats_snap.vec_b, src_stats->vec_b);
        stats_snap.tags[0] = src_stats->tags[0];
        stats_snap.tags[1] = src_stats->tags[1];
        stats_snap.tags[2] = src_stats->tags[2];
        stats_snap.tags[3] = src_stats->tags[3];
        stats_snap.extra_bytes = src_stats->extra_bytes;
        stats_snap.tail = src_stats->tail;
        health_snap = player->health;
        if ((100 * UIV6_TO_S32(health_snap.cur_hp)) / stats_snap.tail.max_hp < PLAYER_LOW_HP_PERCENT)
            is_low = 1;
    }
    return is_low;
}
