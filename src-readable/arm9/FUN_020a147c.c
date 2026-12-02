// FUN_020a147c - readable. matched: src/arm9/FUN_020a147c.c
/* Record the minimum non-zero clamped byte value for play-record stats 10..14. */
#include <psz_ui_v2.h>

void PlayRecord_UpdateMinByteStat(PlayRecordStats *stats, s32 stat_idx, u32 value)
{
    if (stat_idx >= PLAY_RECORD_BYTE_MIN_MIN_IDX && stat_idx <= PLAY_RECORD_BYTE_MIN_MAX_IDX) {
        u8 clamped;
        u8 *entries;

        if (value > PLAY_RECORD_BYTE_CAP)
            value = PLAY_RECORD_BYTE_CAP;
        clamped = value;
        entries = stats->byte_stats;
        if (!entries[stat_idx] || clamped < entries[stat_idx])
            entries[stat_idx] = clamped;
    }
}
