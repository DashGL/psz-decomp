// FUN_020a13c8 - readable. matched: src/arm9/FUN_020a13c8.c
/* Clamp a stat value to 32767 and store it in the play-record max slot if higher. */
#include <psz_hud_sys.h>

void PlayRecord_UpdateMaxStat(PlayRecordStats *stats, u32 raw_value, u32 slot_idx)
{
    if (slot_idx < PLAY_RECORD_MAX_STAT_SLOTS) {
        s32 *slot_ptr;
        s32 narrowed;
        if (raw_value > PLAY_RECORD_STAT_CAP)
            raw_value = PLAY_RECORD_STAT_CAP;
        slot_ptr = &stats->max_stats[slot_idx];
        narrowed = Hud_NarrowS16(raw_value);
        if (narrowed > *slot_ptr)
            *slot_ptr = narrowed;
    }
}
