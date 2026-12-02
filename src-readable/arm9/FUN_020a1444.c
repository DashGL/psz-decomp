// FUN_020a1444 - readable. matched: src/arm9/FUN_020a1444.c
/* Increment a play-record byte stat in range 0..6, saturating at 255. */
#include <psz_ui_v2.h>

void PlayRecord_IncByteStat(PlayRecordStats *stats, s32 stat_idx)
{
    if (stat_idx >= 0 && stat_idx <= PLAY_RECORD_BYTE_INC_MAX_IDX) {
        u8 *entries = stats->byte_stats;

        if (entries[stat_idx] < PLAY_RECORD_BYTE_CAP)
            entries[stat_idx]++;
    }
}
