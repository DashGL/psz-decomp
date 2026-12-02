// FUN_020a1428 - readable. matched: src/arm9/FUN_020a1428.c
/* Increment the bounded play-record halfword counter up to 9999. */
#include <psz_ui_v2.h>

void PlayRecord_IncCounter(PlayRecordStats *stats, u32 slot_idx)
{
    if (slot_idx < PLAY_RECORD_COUNTER_LIMIT) {
        s16 *counters = stats->counters;

        if (counters[slot_idx] < PLAY_RECORD_COUNTER_MAX)
            counters[slot_idx]++;
    }
}
