// FUN_020a145c - readable. matched: src/arm9/FUN_020a145c.c
/* Raise a play-record byte stat in range 7..9 to the clamped value if higher. */
#include <psz_ui_v2.h>

void PlayRecord_UpdateMaxByteStat(PlayRecordStats *stats, s32 stat_idx, u32 value)
{
    if (stat_idx >= PLAY_RECORD_BYTE_MAX_MIN_IDX && stat_idx <= PLAY_RECORD_BYTE_MAX_MAX_IDX) {
        u8 clamped;
        u8 *entries;

        if (value > PLAY_RECORD_BYTE_CAP)
            value = PLAY_RECORD_BYTE_CAP;
        clamped = value;
        entries = stats->byte_stats;
        if (clamped > entries[stat_idx])
            entries[stat_idx] = clamped;
    }
}
